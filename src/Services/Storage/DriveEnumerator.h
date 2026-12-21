#pragma once
namespace PCCleanupPro {
class DriveEnumerator {
public:
    static DriveEnumerator& Instance() { static DriveEnumerator i; return i; }
};
}
