#pragma once
namespace PCCleanupPro {
class DuplicateScanner {
public:
    static DuplicateScanner& Instance() { static DuplicateScanner i; return i; }
};
}
