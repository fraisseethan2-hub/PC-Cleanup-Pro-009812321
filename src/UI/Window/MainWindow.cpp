#include "MainWindow.h"
#include "UI/Navigation/Sidebar.h"
#include "UI/Components/HeaderBar.h"
#include "UI/Components/StatusBar.h"
#include "Core/Logger/Logger.h"
#include "Core/Configuration/ConfigurationManager.h"
#include "Core/System/SystemInfo.h"
#include <d2d1helper.h>
#include <array>
#include <windowsx.h>
#include <cwchar>
#include <string>

namespace PCCleanupPro {
namespace {
constexpr std::array<const wchar_t*, 9> kPageTitles = {
    L"Tableau de bord", L"Analyse", L"Nettoyage", L"Nettoyage Windows",
    L"Maintenance système", L"Analyse du stockage", L"Applications",
    L"Rapports", L"Paramètres"
};
}

MainWindow::MainWindow(HINSTANCE hInstance, ApplicationContext& context)
    : WindowBase(hInstance, L"PCCleanupPro.MainWindow"), m_context(context) {}
MainWindow::~MainWindow() {
    DiscardDeviceResources();
    if (m_dwriteFactory) m_dwriteFactory->Release();
    if (m_d2dFactory) m_d2dFactory->Release();
}
bool MainWindow::CreateDeviceIndependentResources() {
    HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &m_d2dFactory);
    if (FAILED(hr)) return false;
    hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&m_dwriteFactory));
    return SUCCEEDED(hr);
}
bool MainWindow::CreateDeviceResources() {
    if (m_renderTarget) return true;
    RECT rc{}; GetClientRect(m_hwnd, &rc);
    const auto size = D2D1::SizeU(static_cast<UINT32>(rc.right), static_cast<UINT32>(rc.bottom));
    HRESULT hr = m_d2dFactory->CreateHwndRenderTarget(D2D1::RenderTargetProperties(),
        D2D1::HwndRenderTargetProperties(m_hwnd, size), &m_renderTarget);
    if (FAILED(hr)) return false;
    FLOAT x = 96.0f, y = 96.0f; m_d2dFactory->GetDesktopDpi(&x, &y);
    m_dpiScale = x / 96.0f;
    return true;
}
void MainWindow::DiscardDeviceResources() {
    if (m_renderTarget) { m_renderTarget->Release(); m_renderTarget = nullptr; }
}
bool MainWindow::Create() {
    if (!CreateDeviceIndependentResources()) return false;
    auto& config = ConfigurationManager::Instance();
    const int width = config.GetInt(L"window_width", 1320);
    const int height = config.GetInt(L"window_height", 850);
    if (!WindowBase::Create(L"PC Cleanup Pro", width, height,
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN)) return false;
    m_sidebar = std::make_unique<Sidebar>(this);
    m_header = std::make_unique<HeaderBar>(this);
    m_statusBar = std::make_unique<StatusBar>(this);
    return true;
}
void MainWindow::Show(int nCmdShow) { ShowWindow(m_hwnd, nCmdShow); UpdateWindow(m_hwnd); }
void MainWindow::NavigateToPage(int index) {
    if (index < 0 || index >= static_cast<int>(kPageTitles.size())) return;
    m_currentPageIndex = index;
    m_currentPageTitle = kPageTitles[static_cast<size_t>(index)];
    InvalidateRect(m_hwnd, nullptr, FALSE);
}
void MainWindow::OnResize(UINT width, UINT height) {
    if (m_renderTarget && width && height) m_renderTarget->Resize(D2D1::SizeU(width, height));
    InvalidateRect(m_hwnd, nullptr, FALSE);
}
void MainWindow::OnDpiChanged(UINT dpi) {
    m_dpiScale = static_cast<float>(dpi) / 96.0f;
    InvalidateRect(m_hwnd, nullptr, FALSE);
}
void MainWindow::DrawText(const wchar_t* text, const D2D1_RECT_F& rect, float size,
    D2D1_COLOR_F color, DWRITE_FONT_WEIGHT weight) {
    if (!m_renderTarget || !m_dwriteFactory || !text) return;
    IDWriteTextFormat* format = nullptr;
    if (FAILED(m_dwriteFactory->CreateTextFormat(L"Segoe UI", nullptr, weight,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size * m_dpiScale,
        L"fr-FR", &format))) return;
    ID2D1SolidColorBrush* brush = nullptr;
    if (SUCCEEDED(m_renderTarget->CreateSolidColorBrush(color, &brush))) {
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        m_renderTarget->DrawTextW(text, static_cast<UINT32>(wcslen(text)), format, rect, brush);
        brush->Release();
    }
    format->Release();
}
void MainWindow::OnPaint() {
    if (!CreateDeviceResources()) return;
    m_renderTarget->BeginDraw();
    m_renderTarget->Clear(D2D1::ColorF(0x171A21));
    const auto s = m_renderTarget->GetSize();
    const float side = m_sidebarWidth * m_dpiScale;
    const float header = m_headerHeight * m_dpiScale;
    const float status = m_statusHeight * m_dpiScale;

    ID2D1SolidColorBrush* brush = nullptr;
    m_renderTarget->CreateSolidColorBrush(D2D1::ColorF(0x202530), &brush);
    if (brush) {
        m_renderTarget->FillRectangle(D2D1::RectF(0,0,side,s.height), brush);
        brush->SetColor(D2D1::ColorF(0x1C212B));
        m_renderTarget->FillRectangle(D2D1::RectF(side,0,s.width,header), brush);
        brush->SetColor(D2D1::ColorF(0x12161D));
        m_renderTarget->FillRectangle(D2D1::RectF(side,s.height-status,s.width,s.height), brush);
        brush->Release();
    }

    DrawText(L"PC CLEANUP PRO", D2D1::RectF(24,22,side-16,52), 16,
        D2D1::ColorF(0xF2F5FA), DWRITE_FONT_WEIGHT_BOLD);
    DrawText(L"MAINTENANCE WINDOWS", D2D1::RectF(25,57,side-15,78), 9,
        D2D1::ColorF(0x8B96A8), DWRITE_FONT_WEIGHT_SEMI_BOLD);
    DrawText(m_currentPageTitle.c_str(), D2D1::RectF(side+30,17,s.width-24,header-8), 21,
        D2D1::ColorF(0xF3F5F8), DWRITE_FONT_WEIGHT_SEMI_BOLD);

    const float left = side + 30.0f, top = header + 28.0f;
    DrawText(m_currentPageTitle.c_str(), D2D1::RectF(left,top,left+700,top+42), 25,
        D2D1::ColorF(0xF4F6FA), DWRITE_FONT_WEIGHT_BOLD);
    const wchar_t* descriptions[] = {
        L"Vue d'ensemble de votre ordinateur, de son stockage et de l'activité récente.",
        L"Choisissez une analyse pour examiner les fichiers temporaires et l'occupation du disque.",
        L"Consultez les éléments identifiés avant de lancer une opération de nettoyage contrôlée.",
        L"Examinez les catégories Windows nettoyables via les mécanismes pris en charge.",
        L"Informations système, magasin de composants et stockage réservé Windows.",
        L"Explorez les lecteurs, les fichiers volumineux et la répartition de l'espace disque.",
        L"Applications installées et emplacements de données temporaires détectables.",
        L"Historique des analyses, opérations et rapports enregistrés localement.",
        L"Préférences d'affichage, d'analyse, de nettoyage et de confidentialité."
    };
    DrawText(descriptions[m_currentPageIndex], D2D1::RectF(left,top+48,left+780,top+95), 12,
        D2D1::ColorF(0xAAB4C3));

    const float cardW = (s.width-side-90.0f)/2.0f;
    const float cardH = 116.0f;
    const wchar_t* labels[4]{};
    const wchar_t* values[4]{};
    if (m_currentPageIndex == 0) {
        labels[0]=L"SYSTÈME"; values[0]=L"Windows - informations disponibles";
        labels[1]=L"STOCKAGE"; values[1]=L"Lecteurs détectés par Windows";
        labels[2]=L"ANALYSE"; values[2]=L"Aucune analyse lancée";
        labels[3]=L"PROTECTION"; values[3]=L"Nettoyage manuel avec confirmation";
    } else {
        labels[0]=L"ÉTAT"; values[0]=L"Module prêt";
        labels[1]=L"RÉSULTATS"; values[1]=L"Aucune donnée simulée";
        labels[2]=L"ACTIONS"; values[2]=L"Les opérations seront affichées ici";
        labels[3]=L"HISTORIQUE"; values[3]=L"Données conservées localement";
    }
    for (int i=0;i<4;i++) {
        const int col=i%2, row=i/2;
        const float x=left+col*(cardW+18.0f), y=top+120.0f+row*(cardH+18.0f);
        if (brush) { /* brush was released above */ }
        ID2D1SolidColorBrush* card=nullptr;
        if (SUCCEEDED(m_renderTarget->CreateSolidColorBrush(D2D1::ColorF(0x242B37),&card))) {
            m_renderTarget->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x,y,x+cardW,y+cardH),10,10),card);
            card->Release();
        }
        DrawText(labels[i],D2D1::RectF(x+18,y+17,x+cardW-12,y+40),9,D2D1::ColorF(0x7F9AB8),DWRITE_FONT_WEIGHT_BOLD);
        DrawText(values[i],D2D1::RectF(x+18,y+48,x+cardW-12,y+90),14,D2D1::ColorF(0xE7ECF3),DWRITE_FONT_WEIGHT_SEMI_BOLD);
    }
    if (m_sidebar) m_sidebar->Draw(m_renderTarget);
    if (m_header) m_header->Draw(m_renderTarget);
    if (m_statusBar) m_statusBar->Draw(m_renderTarget);
    DrawText(L"Prêt  •  Les résultats affichés proviennent des modules activés",D2D1::RectF(side+22,s.height-status+7,s.width-12,s.height-4),9,D2D1::ColorF(0x8290A2));
    const HRESULT hr=m_renderTarget->EndDraw();
    if (hr==D2DERR_RECREATE_TARGET) DiscardDeviceResources();
}
LRESULT MainWindow::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch(msg) {
    case WM_PAINT: case WM_DISPLAYCHANGE: {
        PAINTSTRUCT ps; BeginPaint(m_hwnd,&ps); OnPaint(); EndPaint(m_hwnd,&ps); return 0;
    }
    case WM_SIZE: OnResize(LOWORD(lParam),HIWORD(lParam)); return 0;
    case WM_DPICHANGED: {
        auto r=reinterpret_cast<RECT*>(lParam);
        SetWindowPos(m_hwnd,nullptr,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER|SWP_NOACTIVATE);
        OnDpiChanged(HIWORD(wParam)); return 0;
    }
    case WM_LBUTTONUP: {
        const float x=static_cast<float>(GET_X_LPARAM(lParam))/m_dpiScale;
        const float y=static_cast<float>(GET_Y_LPARAM(lParam))/m_dpiScale;
        if (x< m_sidebarWidth && y>=92.0f) {
            const int index=static_cast<int>((y-92.0f)/48.0f);
            NavigateToPage(index);
        }
        return 0;
    }
    case WM_DESTROY: {
        RECT rc{}; GetWindowRect(m_hwnd,&rc);
        auto& config=ConfigurationManager::Instance();
        config.SetInt(L"window_width",rc.right-rc.left);
        config.SetInt(L"window_height",rc.bottom-rc.top);
        config.Save(); PostQuitMessage(0); return 0;
    }
    case WM_ERASEBKGND: return 1;
    }
    return DefWindowProcW(m_hwnd,msg,wParam,lParam);
}
}
