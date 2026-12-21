#pragma once
namespace PCCleanupPro {
class MainWindow;
class ApplicationContext;
class NavigationManager {
public:
    NavigationManager(MainWindow& window, ApplicationContext& context)
        : m_window(window), m_context(context) {}
    void NavigateTo(int pageIndex);
private:
    MainWindow& m_window;
    ApplicationContext& m_context;
};
}
