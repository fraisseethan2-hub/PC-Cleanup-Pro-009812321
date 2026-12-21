#pragma once

#include <Windows.h>
#include <string>

namespace PCCleanupPro {

class WindowBase {
public:
    WindowBase(HINSTANCE hInstance, const std::wstring& className);
    virtual ~WindowBase();

    HWND GetHwnd() const { return m_hwnd; }
    HINSTANCE GetInstance() const { return m_hInstance; }

    bool RegisterWindowClass();
    virtual bool Create(const std::wstring& title, int width, int height,
                        DWORD style = WS_OVERLAPPEDWINDOW,
                        DWORD exStyle = 0);

protected:
    virtual LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) = 0;

    static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    HINSTANCE m_hInstance;
    HWND m_hwnd = nullptr;
    std::wstring m_className;
    bool m_classRegistered = false;
};

} // namespace PCCleanupPro
