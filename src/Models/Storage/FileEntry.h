#pragma once
#include <string>
#include <cstdint>
namespace PCCleanupPro {
struct FileEntry {
    std::wstring path;
    uint64_t sizeBytes = 0;
};
}
