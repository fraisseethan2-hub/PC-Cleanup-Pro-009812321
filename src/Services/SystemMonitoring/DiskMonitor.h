#pragma once
namespace PCCleanupPro {
class DiskMonitor {
public:
    static DiskMonitor& Instance() { static DiskMonitor i; return i; }
};
}
