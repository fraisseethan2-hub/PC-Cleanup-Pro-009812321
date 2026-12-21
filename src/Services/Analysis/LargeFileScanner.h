#pragma once
namespace PCCleanupPro {
class LargeFileScanner {
public:
    static LargeFileScanner& Instance() { static LargeFileScanner i; return i; }
};
}
