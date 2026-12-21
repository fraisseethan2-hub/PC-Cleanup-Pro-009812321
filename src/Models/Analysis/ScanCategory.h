#pragma once
#include <string>
namespace PCCleanupPro {
struct ScanCategory {
    std::wstring id;
    std::wstring displayName;
    bool enabled = true;
};
}
