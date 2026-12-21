#pragma once
#include <d2d1.h>
namespace PCCleanupPro {
class MainWindow;
class Sidebar {
public:
    explicit Sidebar(MainWindow* parent) : m_parent(parent) {}
    void Draw(ID2D1HwndRenderTarget* rt);
private:
    MainWindow* m_parent;
};
}
