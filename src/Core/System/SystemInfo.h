#pragma once

#include <string>
#include <cstdint>
#include <vector>

namespace PCCleanupPro {

struct DriveInfo {
    std::wstring letter;          // "C:"
    std::wstring volumeName;
    std::wstring fileSystem;
    std::wstring driveType;       // Fixed, Removable, etc.
    uint64_t totalBytes = 0;
    uint64_t freeBytes = 0;
    uint64_t usedBytes = 0;
    double usagePercent = 0.0;
};

class SystemInfo {
public:
    bool Refresh();

    // OS
    std::wstring GetWindowsVersionString() const;
    std::wstring GetWindowsEdition() const;
    std::wstring GetArchitecture() const;
    uint32_t GetBuildNumber() const;

    // CPU
    std::wstring GetProcessorName() const;
    int GetPhysicalCoreCount() const;
    int GetLogicalProcessorCount() const;

    // Memory
    uint64_t GetTotalPhysicalMemoryMB() const;
    uint64_t GetAvailablePhysicalMemoryMB() const;
    double GetMemoryUsagePercent() const;

    // Drives
    const std::vector<DriveInfo>& GetDrives() const { return m_drives; }

private:
    bool RefreshOSInfo();
    bool RefreshCpuInfo();
    bool RefreshMemoryInfo();
    bool RefreshDrives();

    std::wstring m_windowsVersion;
    std::wstring m_windowsEdition;
    std::wstring m_architecture;
    uint32_t m_buildNumber = 0;

    std::wstring m_processorName;
    int m_physicalCores = 0;
    int m_logicalProcessors = 0;

    uint64_t m_totalMemoryMB = 0;
    uint64_t m_availableMemoryMB = 0;

    std::vector<DriveInfo> m_drives;
};

} // namespace PCCleanupPro
