#pragma once
namespace PCCleanupPro {
class CleanupProfile {
public:
    static CleanupProfile& Instance() { static CleanupProfile i; return i; }
};
}
