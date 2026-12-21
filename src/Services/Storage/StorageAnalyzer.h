#pragma once
namespace PCCleanupPro {
class StorageAnalyzer {
public:
    static StorageAnalyzer& Instance() { static StorageAnalyzer i; return i; }
};
}
