#pragma once
namespace PCCleanupPro {
class WinSxSAnalyzer {
public:
    static WinSxSAnalyzer& Instance() { static WinSxSAnalyzer i; return i; }
};
}
