#include "Logger.h"

#include <Windows.h>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;

namespace PCCleanupPro {

Logger& Logger::Instance()
{
    static Logger instance;
    return instance;
}

void Logger::Initialize()
{
    std::lock_guard lock(m_mutex);
    if (m_initialized) return;

    // Default log directory if not set yet
    if (m_logDirectory.empty()) {
        wchar_t tempPath[MAX_PATH]{};
        GetTempPathW(MAX_PATH, tempPath);
        m_logDirectory = std::wstring(tempPath) + L"PCCleanupPro\\Logs";
        fs::create_directories(m_logDirectory);
    }

    // Create log file with date
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
    localtime_s(&tm, &time);

    std::wstringstream ss;
    ss << m_logDirectory << L"\\PCCleanupPro_"
       << std::put_time(&tm, L"%Y%m%d") << L".log";

    m_file.open(ss.str(), std::ios::app);
    m_initialized = true;

    // First line
    if (m_file.is_open()) {
        m_file << L"===== PC Cleanup Pro Log Started =====" << std::endl;
    }
}

void Logger::Shutdown()
{
    std::lock_guard lock(m_mutex);
    if (m_file.is_open()) {
        m_file << L"===== PC Cleanup Pro Log Ended =====" << std::endl;
        m_file.close();
    }
    m_initialized = false;
}

void Logger::SetLogDirectory(const std::wstring& path)
{
    std::lock_guard lock(m_mutex);
    m_logDirectory = path;
    fs::create_directories(m_logDirectory);
}

void Logger::SetMinimumLevel(LogLevel level)
{
    std::lock_guard lock(m_mutex);
    m_minLevel = level;
}

void Logger::Trace(const std::wstring& message)    { Log(LogLevel::Trace, message); }
void Logger::Debug(const std::wstring& message)    { Log(LogLevel::Debug, message); }
void Logger::Info(const std::wstring& message)     { Log(LogLevel::Info, message); }
void Logger::Warning(const std::wstring& message)  { Log(LogLevel::Warning, message); }
void Logger::Error(const std::wstring& message)    { Log(LogLevel::Error, message); }
void Logger::Critical(const std::wstring& message) { Log(LogLevel::Critical, message); }

void Logger::Log(LogLevel level, const std::wstring& message)
{
    if (level < m_minLevel) return;

    std::lock_guard lock(m_mutex);

    std::wstringstream line;
    line << GetTimestamp() << L" [" << LevelToString(level) << L"] " << message;

    // Always write to debugger
    OutputDebugStringW((line.str() + L"\n").c_str());

    // Write to file
    if (m_file.is_open()) {
        m_file << line.str() << std::endl;
        m_file.flush();
    }
}

std::wstring Logger::LevelToString(LogLevel level) const
{
    switch (level) {
        case LogLevel::Trace:    return L"TRACE";
        case LogLevel::Debug:    return L"DEBUG";
        case LogLevel::Info:     return L"INFO ";
        case LogLevel::Warning:  return L"WARN ";
        case LogLevel::Error:    return L"ERROR";
        case LogLevel::Critical: return L"CRIT ";
        default:                 return L"?????";
    }
}

std::wstring Logger::GetTimestamp() const
{
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    std::tm tm{};
    localtime_s(&tm, &time);

    std::wstringstream ss;
    ss << std::put_time(&tm, L"%Y-%m-%d %H:%M:%S")
       << L'.' << std::setfill(L'0') << std::setw(3) << ms.count();
    return ss.str();
}

} // namespace PCCleanupPro
