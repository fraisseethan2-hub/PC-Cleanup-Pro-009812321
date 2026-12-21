#include "MainWindow.h"
#include "UI/Navigation/Sidebar.h"
#include "UI/Components/HeaderBar.h"
#include "UI/Components/StatusBar.h"
#include "Core/Logger/Logger.h"
#include "Core/Configuration/ConfigurationManager.h"

#include <d2d1helper.h>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")

namespace PCCleanupPro {

MainWindow::MainWindow(HINSTANCE hInstance, ApplicationContext& context)
    : WindowBase(hInstance, L"PCCleanupPro.MainWindow")
    , m_context(context)
{
}

MainWindow::~MainWindow()
{
    DiscardDeviceResources();
    if (m_dwriteFactory) { m_dwriteFactory->Release(); m_dwriteFactory = nullptr; }
    if (m_d2dFactory) { m_d2dFactory->Release(); m_d2dFactory = nullptr; }
}

bool MainWindow::CreateDeviceIndependentResources()
{
    HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &m_d2dFactory);
    if (FAILED(hr)) {
        Logger::Instance().Error(L"D2D1CreateFactory failed");
        return false;
    }

    hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&m_dwriteFactory));
    if (FAILED(hr)) {
        Logger::Instance().Error(L"DWriteCreateFactory failed");
        return false;
    }

    return true;
}

bool MainWindow::CreateDeviceResources()
{
    if (m_renderTarget) return true;

    RECT rc{};
    GetClientRect(m_hwnd, &rc);

    D2D1_SIZE_U size = D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top);

    HRESULT hr = m_d2dFactory->CreateHwndRenderTarget(
        D2D1::RenderTargetProperties(),
        D2D1::HwndRenderTargetProperties(m_hwnd, size),
        &m_renderTarget);

    if (FAILED(hr)) {
        Logger::Instance().Error(L"CreateHwndRenderTarget failed");
        return false;
    }

    // DPI
    FLOAT dpiX = 96.0f, dpiY = 96.0f;
    m_d2dFactory->GetDesktopDpi(&dpiX, &dpiY);
    m_dpiScale = dpiX / 96.0f;

    return true;
}

void MainWindow::DiscardDeviceResources()
{
    if (m_renderTarget) {
        m_renderTarget->Release();
        m_renderTarget = nullptr;
    }
}

bool MainWindow::Create()
{
    if (!CreateDeviceIndependentResources()) return false;

    auto& config = ConfigurationManager::Instance();
    int width = config.GetInt(L"window_width", 1280);
    int height = config.GetInt(L"window_height", 800);

    if (!WindowBase::Create(L"PC Cleanup Pro", width, height,
                            WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN)) {
        return false;
    }

    // Create UI components
    m_sidebar = std::make_unique<Sidebar>(this);
    m_header = std::make_unique<HeaderBar>(this);
    m_statusBar = std::make_unique<StatusBar>(this);

    return true;
}

void MainWindow::Show(int nCmdShow)
{
    ShowWindow(m_hwnd, nCmdShow);
    UpdateWindow(m_hwnd);
}

void MainWindow::OnResize(UINT width, UINT height)
{
    if (m_renderTarget) {
        m_renderTarget->Resize(D2D1::SizeU(width, height));
    }
    InvalidateRect(m_hwnd, nullptr, FALSE);
}

void MainWindow::OnDpiChanged(UINT dpi)
{
    m_dpiScale = dpi / 96.0f;
    InvalidateRect(m_hwnd, nullptr, FALSE);
}

void MainWindow::OnPaint()
{
    if (!CreateDeviceResources()) return;

    m_renderTarget->BeginDraw();

    // Background - dark theme by default
    m_renderTarget->Clear(D2D1::ColorF(0.11f, 0.12f, 0.14f)); // near black/gray

    D2D1_SIZE_F size = m_renderTarget->GetSize();

    // Sidebar background
    ID2D1SolidColorBrush* brush = nullptr;
    m_renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.15f, 0.16f, 0.19f), &brush);
    if (brush) {
        D2D1_RECT_F sidebarRect = D2D1::RectF(0, 0, m_sidebarWidth * m_dpiScale, size.height);
        m_renderTarget->FillRectangle(sidebarRect, brush);

        // Header bar
        brush->SetColor(D2D1::ColorF(0.13f, 0.14f, 0.17f));
        D2D1_RECT_F headerRect = D2D1::RectF(m_sidebarWidth * m_dpiScale, 0, size.width, m_headerHeight * m_dpiScale);
        m_renderTarget->FillRectangle(headerRect, brush);

        // Status bar
        brush->SetColor(D2D1::ColorF(0.10f, 0.11f, 0.13f));
        D2D1_RECT_F statusRect = D2D1::RectF(m_sidebarWidth * m_dpiScale,
                                             size.height - m_statusHeight * m_dpiScale,
                                             size.width, size.height);
        m_renderTarget->FillRectangle(statusRect, brush);

        brush->Release();
    }

    // Content area placeholder text
    if (m_dwriteFactory) {
        IDWriteTextFormat* textFormat = nullptr;
        m_dwriteFactory->CreateTextFormat(
            L"Segoe UI", nullptr,
            DWRITE_FONT_WEIGHT_SEMI_BOLD,
            DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL,
            20.0f * m_dpiScale,
            L"fr-FR",
            &textFormat);

        if (textFormat) {
            ID2D1SolidColorBrush* textBrush = nullptr;
            m_renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.90f, 0.91f, 0.93f), &textBrush);
            if (textBrush) {
                D2D1_RECT_F contentRect = D2D1::RectF(
                    m_sidebarWidth * m_dpiScale + 24.0f,
                    m_headerHeight * m_dpiScale + 24.0f,
                    size.width - 24.0f,
                    size.height - m_statusHeight * m_dpiScale - 24.0f);

                m_renderTarget->DrawTextW(
                    m_currentPageTitle.c_str(),
                    static_cast<UINT32>(m_currentPageTitle.length()),
                    textFormat,
                    contentRect,
                    textBrush);

                textBrush->Release();
            }
            textFormat->Release();
        }
    }

    // Draw components if present
    if (m_sidebar) m_sidebar->Draw(m_renderTarget);
    if (m_header) m_header->Draw(m_renderTarget);
    if (m_statusBar) m_statusBar->Draw(m_renderTarget);

    HRESULT hr = m_renderTarget->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        DiscardDeviceResources();
    }
}

LRESULT MainWindow::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_PAINT:
    case WM_DISPLAYCHANGE:
    {
        PAINTSTRUCT ps;
        BeginPaint(m_hwnd, &ps);
        OnPaint();
        EndPaint(m_hwnd, &ps);
        return 0;
    }

    case WM_SIZE:
        OnResize(LOWORD(lParam), HIWORD(lParam));
        return 0;

    case WM_DPICHANGED:
    {
        auto rect = reinterpret_cast<RECT*>(lParam);
        SetWindowPos(m_hwnd, nullptr,
            rect->left, rect->top,
            rect->right - rect->left, rect->bottom - rect->top,
            SWP_NOZORDER | SWP_NOACTIVATE);
        OnDpiChanged(HIWORD(wParam));
        return 0;
    }

    case WM_DESTROY:
        // Save window size
        {
            RECT rc{};
            GetWindowRect(m_hwnd, &rc);
            auto& config = ConfigurationManager::Instance();
            config.SetInt(L"window_width", rc.right - rc.left);
            config.SetInt(L"window_height", rc.bottom - rc.top);
            config.Save();
        }
        PostQuitMessage(0);
        return 0;

    case WM_ERASEBKGND:
        return 1; // We handle background ourselves
    }

    return DefWindowProcW(m_hwnd, msg, wParam, lParam);
}

} // namespace PCCleanupPro
