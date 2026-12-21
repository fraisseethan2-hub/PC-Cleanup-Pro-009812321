#include "Sidebar.h"
#include "UI/Window/MainWindow.h"
#include <dwrite.h>
#include <array>

namespace PCCleanupPro {
void Sidebar::Draw(ID2D1HwndRenderTarget* rt) {
    if (!rt || !m_parent) return;
    IDWriteFactory* factory=m_parent->GetDWriteFactory();
    if (!factory) return;
    static constexpr std::array<const wchar_t*,9> names={
        L"01  Tableau de bord",L"02  Analyse",L"03  Nettoyage",
        L"04  Nettoyage Windows",L"05  Maintenance système",
        L"06  Analyse du stockage",L"07  Applications",L"08  Rapports",L"09  Paramètres"
    };
    IDWriteTextFormat* format=nullptr;
    if (FAILED(factory->CreateTextFormat(L"Segoe UI",nullptr,DWRITE_FONT_WEIGHT_MEDIUM,
        DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,11.5f,L"fr-FR",&format))) return;
    for (int i=0;i<static_cast<int>(names.size());++i) {
        const float y=92.0f+i*48.0f;
        ID2D1SolidColorBrush* brush=nullptr;
        const bool selected=m_parent->CurrentPageIndex()==i;
        rt->CreateSolidColorBrush(selected?D2D1::ColorF(0x2E6FD8):D2D1::ColorF(0x202530),&brush);
        if (brush) {
            if(selected) rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(12,y-7,235,y+33),7,7),brush);
            brush->SetColor(selected?D2D1::ColorF(0xFFFFFF):D2D1::ColorF(0xB6C0CF));
            rt->DrawTextW(names[i],static_cast<UINT32>(wcslen(names[i])),format,
                D2D1::RectF(25,y+3,230,y+27),brush);
            brush->Release();
        }
    }
    format->Release();
}
}
