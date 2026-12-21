#pragma once
namespace PCCleanupPro {
class AppCacheScanner {
public:
    static AppCacheScanner& Instance() { static AppCacheScanner i; return i; }
};
}
