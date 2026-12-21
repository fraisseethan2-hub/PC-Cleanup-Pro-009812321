#pragma once

#include <string>
#include <vector>
#include <optional>
#include <mutex>
#include <cstdint>

struct sqlite3;
struct sqlite3_stmt;

namespace PCCleanupPro {

class Database {
public:
    static Database& Instance();

    bool Open(const std::wstring& path);
    void Close();
    bool IsOpen() const;
    bool InitializeSchema();

    // Generic helpers
    bool Execute(const std::string& sql);
    bool Execute(const std::wstring& sql);

    // Prepared statement helpers (simplified)
    int64_t LastInsertRowId() const;
    int Changes() const;

    // High-level operations used by services
    bool SaveSetting(const std::string& key, const std::string& value);
    std::optional<std::string> GetSetting(const std::string& key);

    bool InsertScanHistory(const std::string& scanType, int64_t itemsFound,
                           int64_t bytesFound, int durationMs, const std::string& status);
    bool InsertCleanupHistory(const std::string& cleanupType, int64_t itemsRemoved,
                              int64_t bytesFreed, int durationMs, const std::string& status);

private:
    Database() = default;
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool CreateTables();
    std::string WideToUtf8(const std::wstring& wide) const;

    sqlite3* m_db = nullptr;
    std::mutex m_mutex;
    std::wstring m_path;
};

} // namespace PCCleanupPro
