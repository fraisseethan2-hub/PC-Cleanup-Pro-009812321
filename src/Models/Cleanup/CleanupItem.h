#pragma once
#include <string>
#include <cstdint>
namespace PCCleanupPro {
struct CleanupItem {
    std::wstring path;
    uint64_t sizeBytes = 0;
    bool selected = false;
};
}
