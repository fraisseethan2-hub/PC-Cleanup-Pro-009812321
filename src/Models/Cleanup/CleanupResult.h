#pragma once
#include <cstdint>
namespace PCCleanupPro {
struct CleanupResult {
    int64_t itemsRemoved = 0;
    int64_t bytesFreed = 0;
    bool success = false;
};
}
