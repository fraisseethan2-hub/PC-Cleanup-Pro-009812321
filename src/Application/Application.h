#pragma once

#include <Windows.h>
#include <memory>
#include <string>

namespace PCCleanupPro {

class MainWindow;
class ApplicationContext;
class NavigationManager;

class Application {
public:
    explicit Application(HINSTANCE hInstance);
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    bool Initialize();
    int Run(int nCmdShow);

    HINSTANCE GetInstance() const { return m_hInstance; }
    ApplicationContext& GetContext() { return *m_context; }

private:
    HINSTANCE m_hInstance;
    std::unique_ptr<ApplicationContext> m_context;
    std::unique_ptr<MainWindow> m_mainWindow;
    std::unique_ptr<NavigationManager> m_navigation;

    bool InitializeCommonControls();
    bool InitializeDirect2D();
};

} // namespace PCCleanupPro
