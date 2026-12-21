#pragma once

namespace PCCleanupPro {

class Database;

namespace Schema {

bool CreateAllTables(Database& db);

// Individual table creators (for tests / migrations)
bool CreateSettingsTable(Database& db);
bool CreateScanHistoryTable(Database& db);
bool CreateCleanupHistoryTable(Database& db);
bool CreateScanResultsTable(Database& db);
bool CreateCleanupItemsTable(Database& db);
bool CreateAlertsTable(Database& db);
bool CreateReportsTable(Database& db);
bool CreateRecentActivityTable(Database& db);
bool CreateDashboardPreferencesTable(Database& db);
bool CreateExclusionsTable(Database& db);

} // namespace Schema

} // namespace PCCleanupPro
