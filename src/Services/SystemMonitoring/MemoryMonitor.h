#pragma once
namespace PCCleanupPro {
class MemoryMonitor {
public:
    static MemoryMonitor& Instance() { static MemoryMonitor i; return i; }
};
}
