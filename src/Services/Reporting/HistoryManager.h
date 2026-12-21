#pragma once
namespace PCCleanupPro {
class HistoryManager {
public:
    static HistoryManager& Instance() { static HistoryManager i; return i; }
};
}
