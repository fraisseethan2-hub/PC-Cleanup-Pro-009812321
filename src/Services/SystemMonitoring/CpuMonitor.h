#pragma once
namespace PCCleanupPro {
class CpuMonitor {
public:
    static CpuMonitor& Instance() { static CpuMonitor i; return i; }
};
}
