#pragma once
namespace PCCleanupPro {
class AppEnumerator {
public:
    static AppEnumerator& Instance() { static AppEnumerator i; return i; }
};
}
