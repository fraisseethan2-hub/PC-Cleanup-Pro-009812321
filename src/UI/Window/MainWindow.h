#pragma once
#include "WindowBase.h"
#include "Application/ApplicationContext.h"
#include <d2d1.h>
#include <dwrite.h>
#include <memory>
#include <string>

namespace PCCleanupPro {
class NavigationManager;
class Sidebar;
class HeaderBar;
class StatusBar;

class MainWindow : public WindowBase {
public:
    MainWindow(HINSTANCE hInstance, ApplicationContext& context);
    ~MainWindow() override;
    bool Create();
    void Show(int nCmdShow);
    void SetNavigationManager(NavigationManager* nav) { m_navigation = nav; }
    void NavigateToPage(int index);
    int CurrentPageIndex() const { return m_currentPageIndex; }
    ID2D1Factory* GetD2DFactory() const { return m_d2dFactory; }
    IDWriteFactory* GetDWriteFactory() const { return m_dwriteFactory; }
    ID2D1HwndRenderTarget* GetRenderTarget() const { return m_renderTarget; }

protected:
    LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;

private:
    bool CreateDeviceIndependentResources();
    bool CreateDeviceResources();
    void DiscardDeviceResources();
    void OnPaint();
    void OnResize(UINT width, UINT height);
    void OnDpiChanged(UINT dpi);
    void DrawText(const wchar_t* text, const D2D1_RECT_F& rect, float size,
                  D2D1_COLOR_F color, DWRITE_FONT_WEIGHT weight = DWRITE_FONT_WEIGHT_NORMAL);

    ApplicationContext& m_context;
    NavigationManager* m_navigation = nullptr;
    ID2D1Factory* m_d2dFactory = nullptr;
    IDWriteFactory* m_dwriteFactory = nullptr;
    ID2D1HwndRenderTarget* m_renderTarget = nullptr;
    std::unique_ptr<Sidebar> m_sidebar;
    std::unique_ptr<HeaderBar> m_header;
    std::unique_ptr<StatusBar> m_statusBar;
    float m_sidebarWidth = 248.0f;
    float m_headerHeight = 66.0f;
    float m_statusHeight = 30.0f;
    float m_dpiScale = 1.0f;
    int m_currentPageIndex = 0;
    std::wstring m_currentPageTitle = L"Tableau de bord";
};
}
