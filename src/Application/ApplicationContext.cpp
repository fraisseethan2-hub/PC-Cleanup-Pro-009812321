#include "ApplicationContext.h"
#include "Core/Configuration/ConfigurationManager.h"
#include "Core/Database/Database.h"
#include "Core/Logger/Logger.h"
#include "Services/SystemMonitoring/SystemMonitor.h"
#include "Services/Analysis/AnalysisEngine.h"
#include "Services/Cleanup/CleanupEngine.h"
#include "Services/Reporting/ReportGenerator.h"
#include "UI/Themes/ThemeManager.h"

#include <ShlObj.h>
#include <filesystem>

namespace fs = std::filesystem;

namespace PCCleanupPro {

ApplicationContext::ApplicationContext() = default;
ApplicationContext::~ApplicationContext() {
    Shutdown();
}

bool ApplicationContext::CreateAppDataDirectories()
{
    // %LOCALAPPDATA%\\PCCleanupPro
    wchar_t* localAppData = nullptr;
    HRESULT hr = SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &localAppData);
    if (FAILED(hr) || !localAppData) {
        Logger::Instance().Error(L"Failed to retrieve LocalAppData path");
        return false;
    }

    m_appDataPath = std::wstring(localAppData) + L"\\PCCleanupPro";
    CoTaskMemFree(localAppData);

    m_databasePath = m_appDataPath + L"\\Database";
    m_logsPath     = m_appDataPath + L"\\Logs";
    m_reportsPath  = m_appDataPath + L"\\Reports";
    m_configPath   = m_appDataPath + L"\\Configuration";
    m_cachePath    = m_appDataPath + L"\\Cache";

    try {
        fs::create_directories(m_databasePath);
        fs::create_directories(m_logsPath);
        fs::create_directories(m_reportsPath);
        fs::create_directories(m_configPath);
        fs::create_directories(m_cachePath);
    }
    catch (const fs::filesystem_error& e) {
        Logger::Instance().Error(L"Failed to create application directories: " +
            std::wstring(e.what(), e.what() + strlen(e.what())));
        return false;
    }

    return true;
}

bool ApplicationContext::Initialize()
{
    if (m_initialized) {
        return true;
    }

    if (!CreateAppDataDirectories()) {
        return false;
    }

    // Logger already initialized in main, but ensure path is set
    Logger::Instance().SetLogDirectory(m_logsPath);

    // Configuration
    auto& config = ConfigurationManager::Instance();
    config.SetConfigPath(m_configPath + L"\\settings.json");
    if (!config.Load()) {
        config.CreateDefaults();
        config.Save();
    }

    // Database
    auto& db = Database::Instance();
    if (!db.Open(m_databasePath + L"\\PCCleanupPro.db")) {
        Logger::Instance().Error(L"Failed to open database");
        return false;
    }
    if (!db.InitializeSchema()) {
        Logger::Instance().Error(L"Failed to initialize database schema");
        return false;
    }

    // Services will be created on demand via singletons / accessors
    m_initialized = true;
    Logger::Instance().Info(L"ApplicationContext initialized. Data path: " + m_appDataPath);
    return true;
}

void ApplicationContext::Shutdown()
{
    if (!m_initialized) return;

    Database::Instance().Close();
    ConfigurationManager::Instance().Save();

    m_initialized = false;
}

ConfigurationManager& ApplicationContext::Config()
{
    return ConfigurationManager::Instance();
}

Database& ApplicationContext::Db()
{
    return Database::Instance();
}

SystemMonitor& ApplicationContext::Monitor()
{
    return SystemMonitor::Instance();
}

AnalysisEngine& ApplicationContext::Analysis()
{
    return AnalysisEngine::Instance();
}

CleanupEngine& ApplicationContext::Cleanup()
{
    return CleanupEngine::Instance();
}

ReportGenerator& ApplicationContext::Reports()
{
    return ReportGenerator::Instance();
}

ThemeManager& ApplicationContext::Themes()
{
    return ThemeManager::Instance();
}

} // namespace PCCleanupPro
