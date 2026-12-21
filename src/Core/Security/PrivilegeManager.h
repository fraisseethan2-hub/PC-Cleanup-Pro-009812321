#pragma once
namespace PCCleanupPro {
class PrivilegeManager {
public:
    static bool IsElevated();
    static bool RequestElevation();
};
}
