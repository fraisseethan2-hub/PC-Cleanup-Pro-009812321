#pragma once
namespace PCCleanupPro {
class NotificationService {
public:
    static NotificationService& Instance() { static NotificationService i; return i; }
};
}
