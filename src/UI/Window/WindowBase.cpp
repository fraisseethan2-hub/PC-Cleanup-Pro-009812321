#include "WindowBase.h"
#include "Core/Logger/Logger.h"
#include "Resources/resource.h"

namespace PCCleanupPro {

WindowBase::WindowBase(HINSTANCE hInstance, const std::wstring& className)
    : m_hInstance(hInstance)
    , m_className(className)
{
}

WindowBase::~WindowBase()
{
    if (m_hwnd) {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }
}

bool WindowBase::RegisterWindowClass()
{
    if (m_classRegistered) return true;

    // Load application icon from resources
    HICON hIcon = static_cast<HICON>(LoadImageW(
        m_hInstance,
        MAKEINTRESOURCEW(IDI_APPICON),
        IMAGE_ICON,
        0, 0,                       // Use actual size
        LR_DEFAULTSIZE | LR_SHARED));

    HICON hIconSm = static_cast<HICON>(LoadImageW(
        m_hInstance,
        MAKEINTRESOURCEW(IDI_APPICON),
        IMAGE_ICON,
        GetSystemMetrics(SM_CXSMICON),
        GetSystemMetrics(SM_CYSMICON),
        LR_SHARED));

    // Fallback to system icon if resource is missing (e.g. during early development)
    if (!hIcon) {
        hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    }
    if (!hIconSm) {
        hIconSm = LoadIconW(nullptr, IDI_APPLICATION);
    }

    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = StaticWndProc;
    wc.hInstance     = m_hInstance;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = nullptr;          // Painted with Direct2D
    wc.lpszClassName = m_className.c_str();
    wc.hIcon         = hIcon;
    wc.hIconSm       = hIconSm;

    if (!RegisterClassExW(&wc)) {
        Logger::Instance().Error(L"RegisterClassEx failed for " + m_className);
        return false;
    }

    m_classRegistered = true;
    return true;
}

bool WindowBase::Create(const std::wstring& title, int width, int height,
                        DWORD style, DWORD exStyle)
{
    if (!RegisterWindowClass()) return false;

    m_hwnd = CreateWindowExW(
        exStyle,
        m_className.c_str(),
        title.c_str(),
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        width, height,
        nullptr, nullptr,
        m_hInstance,
        this);

    if (!m_hwnd) {
        Logger::Instance().Error(L"CreateWindowEx failed");
        return false;
    }

    return true;
}

LRESULT CALLBACK WindowBase::StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    WindowBase* pThis = nullptr;

    if (msg == WM_NCCREATE) {
        auto cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        pThis = reinterpret_cast<WindowBase*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
        pThis->m_hwnd = hwnd;
    }
    else {
        pThis = reinterpret_cast<WindowBase*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }

    if (pThis) {
        return pThis->HandleMessage(msg, wParam, lParam);
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

} // namespace PCCleanupPro
