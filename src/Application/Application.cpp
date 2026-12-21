#include "Application.h"
#include "ApplicationContext.h"
#include "UI/Window/MainWindow.h"
#include "UI/Navigation/NavigationManager.h"
#include "Core/Logger/Logger.h"
#include "Core/System/SystemInfo.h"

#include <CommCtrl.h>
#include <d2d1.h>
#include <dwrite.h>

#pragma comment(lib, "Comctl32.lib")
#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")

namespace PCCleanupPro {

Application::Application(HINSTANCE hInstance)
    : m_hInstance(hInstance)
{
}

Application::~Application() = default;

bool Application::InitializeCommonControls()
{
    INITCOMMONCONTROLSEX icc{};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_WIN95_CLASSES | ICC_STANDARD_CLASSES | ICC_BAR_CLASSES |
                ICC_LISTVIEW_CLASSES | ICC_TAB_CLASSES | ICC_PROGRESS_CLASS;
    return InitCommonControlsEx(&icc) != FALSE;
}

bool Application::InitializeDirect2D()
{
    // Direct2D factory is created later in the window; we just verify the DLLs are present
    HMODULE hD2D = LoadLibraryW(L"d2d1.dll");
    if (!hD2D) {
        Logger::Instance().Error(L"d2d1.dll not found - Direct2D is required");
        return false;
    }
    FreeLibrary(hD2D);

    HMODULE hDWrite = LoadLibraryW(L"dwrite.dll");
    if (!hDWrite) {
        Logger::Instance().Error(L"dwrite.dll not found - DirectWrite is required");
        return false;
    }
    FreeLibrary(hDWrite);

    return true;
}

bool Application::Initialize()
{
    Logger::Instance().Info(L"Initializing application...");

    if (!InitializeCommonControls()) {
        Logger::Instance().Error(L"Failed to initialize common controls");
        return false;
    }

    if (!InitializeDirect2D()) {
        return false;
    }

    // Create application context (shared services, config, etc.)
    m_context = std::make_unique<ApplicationContext>();
    if (!m_context->Initialize()) {
        Logger::Instance().Error(L"Failed to initialize application context");
        return false;
    }

    // Create main window
    m_mainWindow = std::make_unique<MainWindow>(m_hInstance, *m_context);
    if (!m_mainWindow->Create()) {
        Logger::Instance().Error(L"Failed to create main window");
        return false;
    }

    // Navigation manager
    m_navigation = std::make_unique<NavigationManager>(*m_mainWindow, *m_context);
    m_mainWindow->SetNavigationManager(m_navigation.get());

    // Log basic system info
    SystemInfo sysInfo;
    if (sysInfo.Refresh()) {
        Logger::Instance().Info(L"OS: " + sysInfo.GetWindowsVersionString());
        Logger::Instance().Info(L"CPU: " + sysInfo.GetProcessorName());
        Logger::Instance().Info(L"RAM: " + std::to_wstring(sysInfo.GetTotalPhysicalMemoryMB()) + L" MB");
    }

    Logger::Instance().Info(L"Application initialized successfully");
    return true;
}

int Application::Run(int nCmdShow)
{
    if (!m_mainWindow) {
        return 1;
    }

    m_mainWindow->Show(nCmdShow);

    // Standard Win32 message loop
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}

} // namespace PCCleanupPro
