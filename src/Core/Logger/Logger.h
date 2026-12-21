#pragma once

#include <string>
#include <fstream>
#include <mutex>
#include <memory>

namespace PCCleanupPro {

enum class LogLevel {
    Trace,
    Debug,
    Info,
    Warning,
    Error,
    Critical
};

class Logger {
public:
    static Logger& Instance();

    void Initialize();
    void Shutdown();
    void SetLogDirectory(const std::wstring& path);
    void SetMinimumLevel(LogLevel level);

    void Trace(const std::wstring& message);
    void Debug(const std::wstring& message);
    void Info(const std::wstring& message);
    void Warning(const std::wstring& message);
    void Error(const std::wstring& message);
    void Critical(const std::wstring& message);

    void Log(LogLevel level, const std::wstring& message);

private:
    Logger() = default;
    ~Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::wstring LevelToString(LogLevel level) const;
    std::wstring GetTimestamp() const;
    void WriteLine(const std::wstring& line);

    std::mutex m_mutex;
    std::wofstream m_file;
    std::wstring m_logDirectory;
    LogLevel m_minLevel = LogLevel::Info;
    bool m_initialized = false;
};

} // namespace PCCleanupPro
