#include "SystemInfo.h"
#include "Core/Logger/Logger.h"

#include <Windows.h>
#include <VersionHelpers.h>
#include <intrin.h>

namespace PCCleanupPro {

bool SystemInfo::Refresh()
{
    bool ok = true;
    ok &= RefreshOSInfo();
    ok &= RefreshCpuInfo();
    ok &= RefreshMemoryInfo();
    ok &= RefreshDrives();
    return ok;
}

bool SystemInfo::RefreshOSInfo()
{
    // Use RtlGetVersion for accurate version (recommended way)
    using RtlGetVersionPtr = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
    if (!hNtdll) return false;

    auto RtlGetVersion = reinterpret_cast<RtlGetVersionPtr>(GetProcAddress(hNtdll, "RtlGetVersion"));
    if (!RtlGetVersion) return false;

    RTL_OSVERSIONINFOW rovi{};
    rovi.dwOSVersionInfoSize = sizeof(rovi);
    if (RtlGetVersion(&rovi) != 0) return false;

    m_buildNumber = rovi.dwBuildNumber;

    if (rovi.dwMajorVersion == 10) {
        if (rovi.dwBuildNumber >= 22000) {
            m_windowsVersion = L"Windows 11";
        } else {
            m_windowsVersion = L"Windows 10";
        }
    } else {
        m_windowsVersion = L"Windows " + std::to_wstring(rovi.dwMajorVersion);
    }

    // Architecture
#if defined(_M_X64) || defined(__x86_64__)
    m_architecture = L"x64";
#elif defined(_M_ARM64)
    m_architecture = L"ARM64";
#else
    m_architecture = L"x86";
#endif

    // Edition via registry
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        wchar_t edition[256]{};
        DWORD size = sizeof(edition);
        if (RegQueryValueExW(hKey, L"EditionID", nullptr, nullptr,
            reinterpret_cast<LPBYTE>(edition), &size) == ERROR_SUCCESS)
        {
            m_windowsEdition = edition;
        }
        RegCloseKey(hKey);
    }

    return true;
}

bool SystemInfo::RefreshCpuInfo()
{
    // Processor name from registry
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        wchar_t name[256]{};
        DWORD size = sizeof(name);
        if (RegQueryValueExW(hKey, L"ProcessorNameString", nullptr, nullptr,
            reinterpret_cast<LPBYTE>(name), &size) == ERROR_SUCCESS)
        {
            m_processorName = name;
            // Trim
            while (!m_processorName.empty() && m_processorName.back() == L' ')
                m_processorName.pop_back();
        }
        RegCloseKey(hKey);
    }

    SYSTEM_INFO si{};
    GetNativeSystemInfo(&si);
    m_logicalProcessors = static_cast<int>(si.dwNumberOfProcessors);

    // Physical cores (simplified - uses GetLogicalProcessorInformation if available)
    DWORD len = 0;
    GetLogicalProcessorInformation(nullptr, &len);
    if (len > 0) {
        std::vector<SYSTEM_LOGICAL_PROCESSOR_INFORMATION> buffer(len / sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION));
        if (GetLogicalProcessorInformation(buffer.data(), &len)) {
            int cores = 0;
            for (const auto& info : buffer) {
                if (info.Relationship == RelationProcessorCore) {
                    cores++;
                }
            }
            m_physicalCores = cores > 0 ? cores : m_logicalProcessors;
        }
    }
    if (m_physicalCores == 0) m_physicalCores = m_logicalProcessors;

    return true;
}

bool SystemInfo::RefreshMemoryInfo()
{
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    if (!GlobalMemoryStatusEx(&mem)) return false;

    m_totalMemoryMB = mem.ullTotalPhys / (1024 * 1024);
    m_availableMemoryMB = mem.ullAvailPhys / (1024 * 1024);
    return true;
}

bool SystemInfo::RefreshDrives()
{
    m_drives.clear();

    DWORD mask = GetLogicalDrives();
    for (int i = 0; i < 26; ++i) {
        if (!(mask & (1 << i))) continue;

        wchar_t root[] = { static_cast<wchar_t>(L'A' + i), L':', L'\\', L'\0' };
        UINT type = GetDriveTypeW(root);
        if (type == DRIVE_UNKNOWN || type == DRIVE_NO_ROOT_DIR) continue;

        DriveInfo di;
        di.letter = std::wstring(1, static_cast<wchar_t>(L'A' + i)) + L":";

        switch (type) {
            case DRIVE_FIXED:     di.driveType = L"Fixed"; break;
            case DRIVE_REMOVABLE: di.driveType = L"Removable"; break;
            case DRIVE_REMOTE:    di.driveType = L"Network"; break;
            case DRIVE_CDROM:     di.driveType = L"CD-ROM"; break;
            case DRIVE_RAMDISK:   di.driveType = L"RAM Disk"; break;
            default:              di.driveType = L"Unknown"; break;
        }

        ULARGE_INTEGER freeBytesAvailable{}, totalBytes{}, totalFreeBytes{};
        if (GetDiskFreeSpaceExW(root, &freeBytesAvailable, &totalBytes, &totalFreeBytes)) {
            di.totalBytes = totalBytes.QuadPart;
            di.freeBytes = totalFreeBytes.QuadPart;
            di.usedBytes = di.totalBytes - di.freeBytes;
            if (di.totalBytes > 0) {
                di.usagePercent = (static_cast<double>(di.usedBytes) / di.totalBytes) * 100.0;
            }
        }

        wchar_t volumeName[MAX_PATH + 1]{};
        wchar_t fsName[MAX_PATH + 1]{};
        if (GetVolumeInformationW(root, volumeName, MAX_PATH, nullptr, nullptr, nullptr, fsName, MAX_PATH)) {
            di.volumeName = volumeName;
            di.fileSystem = fsName;
        }

        m_drives.push_back(std::move(di));
    }

    return true;
}

std::wstring SystemInfo::GetWindowsVersionString() const
{
    return m_windowsVersion + L" (Build " + std::to_wstring(m_buildNumber) + L")";
}

std::wstring SystemInfo::GetWindowsEdition() const { return m_windowsEdition; }
std::wstring SystemInfo::GetArchitecture() const { return m_architecture; }
uint32_t SystemInfo::GetBuildNumber() const { return m_buildNumber; }

std::wstring SystemInfo::GetProcessorName() const { return m_processorName; }
int SystemInfo::GetPhysicalCoreCount() const { return m_physicalCores; }
int SystemInfo::GetLogicalProcessorCount() const { return m_logicalProcessors; }

uint64_t SystemInfo::GetTotalPhysicalMemoryMB() const { return m_totalMemoryMB; }
uint64_t SystemInfo::GetAvailablePhysicalMemoryMB() const { return m_availableMemoryMB; }

double SystemInfo::GetMemoryUsagePercent() const
{
    if (m_totalMemoryMB == 0) return 0.0;
    return (static_cast<double>(m_totalMemoryMB - m_availableMemoryMB) / m_totalMemoryMB) * 100.0;
}

} // namespace PCCleanupPro
