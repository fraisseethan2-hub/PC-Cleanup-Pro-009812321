#pragma once

#include <string>
#include <unordered_map>
#include <mutex>
#include <optional>

namespace PCCleanupPro {

class ConfigurationManager {
public:
    static ConfigurationManager& Instance();

    void SetConfigPath(const std::wstring& path);
    bool Load();
    bool Save();
    void CreateDefaults();

    // String
    std::wstring GetString(const std::wstring& key, const std::wstring& defaultValue = L"") const;
    void SetString(const std::wstring& key, const std::wstring& value);

    // Bool
    bool GetBool(const std::wstring& key, bool defaultValue = false) const;
    void SetBool(const std::wstring& key, bool value);

    // Int
    int GetInt(const std::wstring& key, int defaultValue = 0) const;
    void SetInt(const std::wstring& key, int value);

    // Theme
    std::wstring GetTheme() const; // "dark", "light", "system"
    void SetTheme(const std::wstring& theme);

    // Language
    std::wstring GetLanguage() const;
    void SetLanguage(const std::wstring& lang);

private:
    ConfigurationManager() = default;
    ConfigurationManager(const ConfigurationManager&) = delete;
    ConfigurationManager& operator=(const ConfigurationManager&) = delete;

    std::wstring m_configPath;
    std::unordered_map<std::wstring, std::wstring> m_values;
    mutable std::mutex m_mutex;
    bool m_dirty = false;
};

} // namespace PCCleanupPro
