#pragma once
namespace PCCleanupPro {
class CacheScanner {
public:
    static CacheScanner& Instance() { static CacheScanner i; return i; }
};
}
