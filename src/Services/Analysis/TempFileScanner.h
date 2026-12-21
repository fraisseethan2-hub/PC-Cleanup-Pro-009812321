#pragma once
namespace PCCleanupPro {
class TempFileScanner {
public:
    static TempFileScanner& Instance() { static TempFileScanner i; return i; }
};
}
