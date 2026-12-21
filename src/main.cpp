// PC Cleanup Pro - Entry Point
// Native Win32 application using Direct2D / DirectWrite

#include "Application/Application.h"
#include "Core/Logger/Logger.h"
#include "Core/Configuration/ConfigurationManager.h"
#include "Core/Database/Database.h"

#include <Windows.h>
#include <objbase.h>

#include <memory>
#include <exception>

using namespace PCCleanupPro;

int WINAPI wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // Initialize COM (required for some Windows APIs and Direct2D)
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    if (FAILED(hr)) {
        MessageBoxW(nullptr, L"Failed to initialize COM.", L"PC Cleanup Pro", MB_ICONERROR | MB_OK);
        return 1;
    }

    int exitCode = 0;

    try {
        // Initialize logging as early as possible
        Logger::Instance().Initialize();
        Logger::Instance().Info(L"PC Cleanup Pro starting...");

        // Load configuration
        auto& config = ConfigurationManager::Instance();
        if (!config.Load()) {
            Logger::Instance().Warning(L"Configuration load failed, using defaults");
            config.CreateDefaults();
        }

        // Create and run the application
        // (Database is opened & schema created inside ApplicationContext)
        Application app(hInstance);
        if (app.Initialize()) {
            exitCode = app.Run(nCmdShow);
        }
        else {
            Logger::Instance().Error(L"Application initialization failed");
            MessageBoxW(nullptr,
                L"Failed to initialize the application.\n"
                L"Please check that the application has write access to %LOCALAPPDATA%\\PCCleanupPro.",
                L"PC Cleanup Pro - Error",
                MB_ICONERROR | MB_OK);
            exitCode = 3;
        }

        Logger::Instance().Info(L"PC Cleanup Pro shutting down (exit code: " + std::to_wstring(exitCode) + L")");
        Logger::Instance().Shutdown();
    }
    catch (const std::exception& ex) {
        // Convert narrow exception message to wide for MessageBox
        int size = MultiByteToWideChar(CP_UTF8, 0, ex.what(), -1, nullptr, 0);
        std::wstring msg(size, 0);
        MultiByteToWideChar(CP_UTF8, 0, ex.what(), -1, msg.data(), size);

        MessageBoxW(nullptr, msg.c_str(), L"PC Cleanup Pro - Fatal Error", MB_ICONERROR | MB_OK);
        exitCode = 100;
    }
    catch (...) {
        MessageBoxW(nullptr, L"An unknown fatal error occurred.", L"PC Cleanup Pro - Fatal Error", MB_ICONERROR | MB_OK);
        exitCode = 101;
    }

    CoUninitialize();
    return exitCode;
}
