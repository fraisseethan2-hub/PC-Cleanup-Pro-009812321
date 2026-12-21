#pragma once
namespace PCCleanupPro {
class CleanupEngine {
public:
    static CleanupEngine& Instance() { static CleanupEngine i; return i; }
};
}
