#pragma once
#include <cstdint>
namespace PCCleanupPro {
struct SystemMetrics {
    double cpuUsage = 0.0;
    uint64_t totalMemoryMB = 0;
    uint64_t usedMemoryMB = 0;
};
}
