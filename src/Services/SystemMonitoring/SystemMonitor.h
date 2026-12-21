#pragma once
namespace PCCleanupPro {
class SystemMonitor {
public:
    static SystemMonitor& Instance() { static SystemMonitor i; return i; }
};
}
