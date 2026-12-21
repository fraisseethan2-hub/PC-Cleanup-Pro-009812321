#pragma once
namespace PCCleanupPro {
class DismHelper {
public:
    static DismHelper& Instance() { static DismHelper i; return i; }
};
}
