#include "ConfigurationManager.h"
#include <Windows.h>
#include "Core/Logger/Logger.h"
#include "Core/Utilities/JsonUtils.h"

#include <fstream>
#include <sstream>

namespace PCCleanupPro {

ConfigurationManager& ConfigurationManager::Instance()
{
    static ConfigurationManager instance;
    return instance;
}

void ConfigurationManager::SetConfigPath(const std::wstring& path)
{
    std::lock_guard lock(m_mutex);
    m_configPath = path;
}

void ConfigurationManager::CreateDefaults()
{
    std::lock_guard lock(m_mutex);
    m_values.clear();

    m_values[L"theme"] = L"system";
    m_values[L"language"] = L"fr";          // default French as per prompt language
    m_values[L"start_with_windows"] = L"false";
    m_values[L"minimize_to_tray"] = L"true";
    m_values[L"confirm_cleanup"] = L"true";
    m_values[L"auto_scan_on_start"] = L"false";
    m_values[L"scan_frequency_hours"] = L"24";
    m_values[L"show_notifications"] = L"true";
    m_values[L"window_width"] = L"1280";
    m_values[L"window_height"] = L"800";
    m_values[L"sidebar_collapsed"] = L"false";
    m_values[L"log_level"] = L"Info";

    m_dirty = true;
}

bool ConfigurationManager::Load()
{
    std::lock_guard lock(m_mutex);
    if (m_configPath.empty()) return false;

    std::ifstream file(m_configPath);
    if (!file.is_open()) {
        return false;
    }

    // Very simple key=value parser (can be replaced by real JSON later)
    m_values.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        auto pos = line.find('=');
        if (pos == std::string::npos) continue;

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        // Convert to wide
        int ksize = MultiByteToWideChar(CP_UTF8, 0, key.c_str(), -1, nullptr, 0);
        std::wstring wkey(ksize - 1, 0);
        MultiByteToWideChar(CP_UTF8, 0, key.c_str(), -1, wkey.data(), ksize);

        int vsize = MultiByteToWideChar(CP_UTF8, 0, value.c_str(), -1, nullptr, 0);
        std::wstring wvalue(vsize - 1, 0);
        MultiByteToWideChar(CP_UTF8, 0, value.c_str(), -1, wvalue.data(), vsize);

        m_values[wkey] = wvalue;
    }

    m_dirty = false;
    Logger::Instance().Info(L"Configuration loaded from " + m_configPath);
    return true;
}

bool ConfigurationManager::Save()
{
    std::lock_guard lock(m_mutex);
    if (m_configPath.empty()) return false;

    std::ofstream file(m_configPath);
    if (!file.is_open()) {
        Logger::Instance().Error(L"Failed to open config for writing: " + m_configPath);
        return false;
    }

    file << "# PC Cleanup Pro Configuration\n";
    file << "# Auto-generated - do not edit manually while the application is running\n\n";

    for (const auto& [key, value] : m_values) {
        // Convert to UTF-8
        int ksize = WideCharToMultiByte(CP_UTF8, 0, key.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string ukey(ksize - 1, 0);
        WideCharToMultiByte(CP_UTF8, 0, key.c_str(), -1, ukey.data(), ksize, nullptr, nullptr);

        int vsize = WideCharToMultiByte(CP_UTF8, 0, value.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string uvalue(vsize - 1, 0);
        WideCharToMultiByte(CP_UTF8, 0, value.c_str(), -1, uvalue.data(), vsize, nullptr, nullptr);

        file << ukey << "=" << uvalue << "\n";
    }

    m_dirty = false;
    Logger::Instance().Info(L"Configuration saved");
    return true;
}

std::wstring ConfigurationManager::GetString(const std::wstring& key, const std::wstring& defaultValue) const
{
    std::lock_guard lock(m_mutex);
    auto it = m_values.find(key);
    return (it != m_values.end()) ? it->second : defaultValue;
}

void ConfigurationManager::SetString(const std::wstring& key, const std::wstring& value)
{
    std::lock_guard lock(m_mutex);
    m_values[key] = value;
    m_dirty = true;
}

bool ConfigurationManager::GetBool(const std::wstring& key, bool defaultValue) const
{
    auto val = GetString(key);
    if (val.empty()) return defaultValue;
    return (val == L"true" || val == L"1" || val == L"yes");
}

void ConfigurationManager::SetBool(const std::wstring& key, bool value)
{
    SetString(key, value ? L"true" : L"false");
}

int ConfigurationManager::GetInt(const std::wstring& key, int defaultValue) const
{
    auto val = GetString(key);
    if (val.empty()) return defaultValue;
    try {
        return std::stoi(val);
    }
    catch (...) {
        return defaultValue;
    }
}

void ConfigurationManager::SetInt(const std::wstring& key, int value)
{
    SetString(key, std::to_wstring(value));
}

std::wstring ConfigurationManager::GetTheme() const
{
    return GetString(L"theme", L"system");
}

void ConfigurationManager::SetTheme(const std::wstring& theme)
{
    SetString(L"theme", theme);
}

std::wstring ConfigurationManager::GetLanguage() const
{
    return GetString(L"language", L"fr");
}

void ConfigurationManager::SetLanguage(const std::wstring& lang)
{
    SetString(L"language", lang);
}

} // namespace PCCleanupPro
