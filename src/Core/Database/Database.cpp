#include "Database.h"
#include "Schema.h"
#include "Core/Logger/Logger.h"

// SQLite amalgamation will be provided by CMake / CI
// For now we include the header; the .c file is compiled separately or linked
#include <sqlite3.h>

#include <Windows.h>
#include <vector>

namespace PCCleanupPro {

Database& Database::Instance()
{
    static Database instance;
    return instance;
}

Database::~Database()
{
    Close();
}

std::string Database::WideToUtf8(const std::wstring& wide) const
{
    if (wide.empty()) return {};
    int size = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string result(size - 1, 0);
    WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, result.data(), size, nullptr, nullptr);
    return result;
}

bool Database::Open(const std::wstring& path)
{
    std::lock_guard lock(m_mutex);
    if (m_db) {
        sqlite3_close(m_db);
        m_db = nullptr;
    }

    m_path = path;
    std::string utf8Path = WideToUtf8(path);

    int rc = sqlite3_open_v2(utf8Path.c_str(), &m_db,
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, nullptr);

    if (rc != SQLITE_OK) {
        Logger::Instance().Error(L"sqlite3_open failed: " +
            std::wstring(sqlite3_errmsg(m_db), sqlite3_errmsg(m_db) + strlen(sqlite3_errmsg(m_db))));
        if (m_db) {
            sqlite3_close(m_db);
            m_db = nullptr;
        }
        return false;
    }

    // Recommended pragmas
    sqlite3_exec(m_db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    sqlite3_exec(m_db, "PRAGMA journal_mode = WAL;", nullptr, nullptr, nullptr);
    sqlite3_exec(m_db, "PRAGMA synchronous = NORMAL;", nullptr, nullptr, nullptr);

    Logger::Instance().Info(L"Database opened: " + path);
    return true;
}

void Database::Close()
{
    std::lock_guard lock(m_mutex);
    if (m_db) {
        sqlite3_close(m_db);
        m_db = nullptr;
        Logger::Instance().Info(L"Database closed");
    }
}

bool Database::IsOpen() const
{
    return m_db != nullptr;
}

bool Database::Execute(const std::string& sql)
{
    std::lock_guard lock(m_mutex);
    if (!m_db) return false;

    char* errMsg = nullptr;
    int rc = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        if (errMsg) {
            Logger::Instance().Error(L"SQL error: " + std::wstring(errMsg, errMsg + strlen(errMsg)));
            sqlite3_free(errMsg);
        }
        return false;
    }
    return true;
}

bool Database::Execute(const std::wstring& sql)
{
    return Execute(WideToUtf8(sql));
}

bool Database::InitializeSchema()
{
    return CreateTables();
}

bool Database::CreateTables()
{
    // Schema definitions are in Schema.cpp / Schema.h
    return Schema::CreateAllTables(*this);
}

int64_t Database::LastInsertRowId() const
{
    if (!m_db) return 0;
    return sqlite3_last_insert_rowid(m_db);
}

int Database::Changes() const
{
    if (!m_db) return 0;
    return sqlite3_changes(m_db);
}

bool Database::SaveSetting(const std::string& key, const std::string& value)
{
    std::string sql = "INSERT OR REPLACE INTO Settings (key, value, updated_at) VALUES ('" +
        key + "', '" + value + "', datetime('now'));";
    return Execute(sql);
}

std::optional<std::string> Database::GetSetting(const std::string& key)
{
    std::lock_guard lock(m_mutex);
    if (!m_db) return std::nullopt;

    std::string sql = "SELECT value FROM Settings WHERE key = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(m_db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return std::nullopt;
    }

    sqlite3_bind_text(stmt, 1, key.c_str(), -1, SQLITE_TRANSIENT);

    std::optional<std::string> result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const char* text = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        if (text) result = text;
    }

    sqlite3_finalize(stmt);
    return result;
}

bool Database::InsertScanHistory(const std::string& scanType, int64_t itemsFound,
                                 int64_t bytesFound, int durationMs, const std::string& status)
{
    std::string sql =
        "INSERT INTO ScanHistory (scan_type, items_found, bytes_found, duration_ms, status, created_at) "
        "VALUES ('" + scanType + "', " + std::to_string(itemsFound) + ", " +
        std::to_string(bytesFound) + ", " + std::to_string(durationMs) + ", '" +
        status + "', datetime('now'));";
    return Execute(sql);
}

bool Database::InsertCleanupHistory(const std::string& cleanupType, int64_t itemsRemoved,
                                    int64_t bytesFreed, int durationMs, const std::string& status)
{
    std::string sql =
        "INSERT INTO CleanupHistory (cleanup_type, items_removed, bytes_freed, duration_ms, status, created_at) "
        "VALUES ('" + cleanupType + "', " + std::to_string(itemsRemoved) + ", " +
        std::to_string(bytesFreed) + ", " + std::to_string(durationMs) + ", '" +
        status + "', datetime('now'));";
    return Execute(sql);
}

} // namespace PCCleanupPro
