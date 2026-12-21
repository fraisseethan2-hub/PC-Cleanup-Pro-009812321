#pragma once
#include <string>
#include <cstdint>
namespace PCCleanupPro {
struct ScanResult {
    std::wstring category;
    int64_t itemCount = 0;
    int64_t totalBytes = 0;
};
}
