#pragma once
namespace PCCleanupPro {
class ThemeManager {
public:
    static ThemeManager& Instance() { static ThemeManager i; return i; }
};
}
