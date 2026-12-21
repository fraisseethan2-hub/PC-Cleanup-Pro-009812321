#include "Schema.h"
#include "Database.h"
#include "Core/Logger/Logger.h"

namespace PCCleanupPro {
namespace Schema {

bool CreateSettingsTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS Settings (
            key         TEXT PRIMARY KEY NOT NULL,
            value       TEXT NOT NULL,
            updated_at  TEXT NOT NULL DEFAULT (datetime('now'))
        );
    )");
}

bool CreateScanHistoryTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS ScanHistory (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            scan_type   TEXT NOT NULL,
            items_found INTEGER NOT NULL DEFAULT 0,
            bytes_found INTEGER NOT NULL DEFAULT 0,
            duration_ms INTEGER NOT NULL DEFAULT 0,
            status      TEXT NOT NULL,
            created_at  TEXT NOT NULL DEFAULT (datetime('now'))
        );
        CREATE INDEX IF NOT EXISTS idx_scan_history_created ON ScanHistory(created_at);
    )");
}

bool CreateCleanupHistoryTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS CleanupHistory (
            id             INTEGER PRIMARY KEY AUTOINCREMENT,
            cleanup_type   TEXT NOT NULL,
            items_removed  INTEGER NOT NULL DEFAULT 0,
            bytes_freed    INTEGER NOT NULL DEFAULT 0,
            duration_ms    INTEGER NOT NULL DEFAULT 0,
            status         TEXT NOT NULL,
            created_at     TEXT NOT NULL DEFAULT (datetime('now'))
        );
        CREATE INDEX IF NOT EXISTS idx_cleanup_history_created ON CleanupHistory(created_at);
    )");
}

bool CreateScanResultsTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS ScanResults (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            scan_id     INTEGER,
            category    TEXT NOT NULL,
            path        TEXT NOT NULL,
            size_bytes  INTEGER NOT NULL DEFAULT 0,
            item_count  INTEGER NOT NULL DEFAULT 0,
            priority    INTEGER NOT NULL DEFAULT 0,
            status      TEXT NOT NULL DEFAULT 'detected',
            created_at  TEXT NOT NULL DEFAULT (datetime('now')),
            FOREIGN KEY (scan_id) REFERENCES ScanHistory(id) ON DELETE CASCADE
        );
    )");
}

bool CreateCleanupItemsTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS CleanupItems (
            id              INTEGER PRIMARY KEY AUTOINCREMENT,
            cleanup_id      INTEGER,
            path            TEXT NOT NULL,
            size_bytes      INTEGER NOT NULL DEFAULT 0,
            category        TEXT NOT NULL,
            was_deleted     INTEGER NOT NULL DEFAULT 0,
            error_message   TEXT,
            created_at      TEXT NOT NULL DEFAULT (datetime('now')),
            FOREIGN KEY (cleanup_id) REFERENCES CleanupHistory(id) ON DELETE CASCADE
        );
    )");
}

bool CreateAlertsTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS Alerts (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            level       TEXT NOT NULL,          -- critical, important, info
            title       TEXT NOT NULL,
            message     TEXT NOT NULL,
            category    TEXT,
            is_read     INTEGER NOT NULL DEFAULT 0,
            created_at  TEXT NOT NULL DEFAULT (datetime('now'))
        );
    )");
}

bool CreateReportsTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS Reports (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            report_type TEXT NOT NULL,
            title       TEXT NOT NULL,
            content     TEXT,                   -- JSON or text content
            file_path   TEXT,                   -- exported file if any
            created_at  TEXT NOT NULL DEFAULT (datetime('now'))
        );
    )");
}

bool CreateRecentActivityTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS RecentActivity (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            activity_type TEXT NOT NULL,       -- scan, cleanup, report, error
            description TEXT NOT NULL,
            details     TEXT,
            created_at  TEXT NOT NULL DEFAULT (datetime('now'))
        );
        CREATE INDEX IF NOT EXISTS idx_recent_activity_created ON RecentActivity(created_at);
    )");
}

bool CreateDashboardPreferencesTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS DashboardPreferences (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            card_id     TEXT NOT NULL UNIQUE,
            visible     INTEGER NOT NULL DEFAULT 1,
            position    INTEGER NOT NULL DEFAULT 0,
            settings    TEXT                    -- JSON for card-specific settings
        );
    )");
}

bool CreateExclusionsTable(Database& db)
{
    return db.Execute(R"(
        CREATE TABLE IF NOT EXISTS Exclusions (
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            path        TEXT NOT NULL UNIQUE,
            reason      TEXT,
            is_folder   INTEGER NOT NULL DEFAULT 0,
            created_at  TEXT NOT NULL DEFAULT (datetime('now'))
        );
    )");
}

bool CreateAllTables(Database& db)
{
    Logger::Instance().Info(L"Creating database schema...");

    bool ok = true;
    ok &= CreateSettingsTable(db);
    ok &= CreateScanHistoryTable(db);
    ok &= CreateCleanupHistoryTable(db);
    ok &= CreateScanResultsTable(db);
    ok &= CreateCleanupItemsTable(db);
    ok &= CreateAlertsTable(db);
    ok &= CreateReportsTable(db);
    ok &= CreateRecentActivityTable(db);
    ok &= CreateDashboardPreferencesTable(db);
    ok &= CreateExclusionsTable(db);

    if (ok) {
        Logger::Instance().Info(L"Database schema created successfully");
    } else {
        Logger::Instance().Error(L"One or more schema tables failed to create");
    }
    return ok;
}

} // namespace Schema
} // namespace PCCleanupPro
