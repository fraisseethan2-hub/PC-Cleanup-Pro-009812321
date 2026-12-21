#pragma once
#include <string>
#include <cstdint>
namespace PCCleanupPro {
struct DriveInfoModel {
    std::wstring letter;
    uint64_t totalBytes = 0;
    uint64_t freeBytes = 0;
};
}
