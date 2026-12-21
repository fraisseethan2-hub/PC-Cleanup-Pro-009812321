#pragma once
namespace PCCleanupPro {
class ReportGenerator {
public:
    static ReportGenerator& Instance() { static ReportGenerator i; return i; }
};
}
