#pragma once
namespace PCCleanupPro {
class SafeFileDeleter {
public:
    static SafeFileDeleter& Instance() { static SafeFileDeleter i; return i; }
};
}
