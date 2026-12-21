#pragma once

#include <memory>
#include <string>

namespace PCCleanupPro {

class ConfigurationManager;
class Database;
class SystemMonitor;
class AnalysisEngine;
class CleanupEngine;
class ReportGenerator;
class ThemeManager;

// Central access point for shared services and state
class ApplicationContext {
public:
    ApplicationContext();
    ~ApplicationContext();

    ApplicationContext(const ApplicationContext&) = delete;
    ApplicationContext& operator=(const ApplicationContext&) = delete;

    bool Initialize();
    void Shutdown();

    // Accessors
    ConfigurationManager& Config();
    Database& Db();
    SystemMonitor& Monitor();
    AnalysisEngine& Analysis();
    CleanupEngine& Cleanup();
    ReportGenerator& Reports();
    ThemeManager& Themes();

    // Paths
    const std::wstring& GetAppDataPath() const { return m_appDataPath; }
    const std::wstring& GetDatabasePath() const { return m_databasePath; }
    const std::wstring& GetLogsPath() const { return m_logsPath; }
    const std::wstring& GetReportsPath() const { return m_reportsPath; }

private:
    bool CreateAppDataDirectories();

    std::wstring m_appDataPath;
    std::wstring m_databasePath;
    std::wstring m_logsPath;
    std::wstring m_reportsPath;
    std::wstring m_configPath;
    std::wstring m_cachePath;

    // Services are owned by singletons or by this context
    bool m_initialized = false;
};

} // namespace PCCleanupPro
