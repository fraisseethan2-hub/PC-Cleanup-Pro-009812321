#pragma once
namespace PCCleanupPro {
class AnalysisEngine {
public:
    static AnalysisEngine& Instance() { static AnalysisEngine i; return i; }
};
}
