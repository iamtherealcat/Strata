#pragma once
#include <windows.h>

namespace studio::win32 {
// Blurs what lies behind the menu. A second window sits right below the menu and lets the desktop compositor do the work,
// so the blur ends exactly at the crystal outline.
class Backdrop {
  public:
    bool Create(HINSTANCE instance);
    HWND Window() const { return window; }
    void Shape(float scale);
    void Show(bool visible) const { ShowWindow(window, visible ? SW_SHOWNOACTIVATE : SW_HIDE); }
    // Moves and sizes menu and blur in one step.
    static void Move(HWND menu, HWND blur, int x, int y, int width, int height);
    ~Backdrop();

  private:
    HWND window = nullptr;
};
} // namespace studio::win32
