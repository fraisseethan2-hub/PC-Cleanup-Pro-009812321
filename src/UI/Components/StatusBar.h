#pragma once
#include <d2d1.h>
namespace PCCleanupPro {
class MainWindow;
class StatusBar {
public:
    explicit StatusBar(MainWindow* parent) : m_parent(parent) {}
    void Draw(ID2D1HwndRenderTarget* rt);
private:
    MainWindow* m_parent;
};
}
