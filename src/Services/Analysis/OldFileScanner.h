#pragma once
namespace PCCleanupPro {
class OldFileScanner {
public:
    static OldFileScanner& Instance() { static OldFileScanner i; return i; }
};
}
