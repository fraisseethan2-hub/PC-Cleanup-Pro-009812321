#pragma once
namespace PCCleanupPro {
class ReservedStorageInfo {
public:
    static ReservedStorageInfo& Instance() { static ReservedStorageInfo i; return i; }
};
}
