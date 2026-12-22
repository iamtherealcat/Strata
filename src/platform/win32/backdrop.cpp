#include "backdrop.hpp"
#include "../../config/layout.hpp"

namespace studio::win32 {
namespace {
struct AccentPolicy { int state, flags; unsigned gradient; int animation; };
struct CompositionData { int attribute; void* data; SIZE_T size; };
constexpr wchar_t className[] = L"StrataBackdrop";
LRESULT CALLBACK Procedure(HWND window, UINT message, WPARAM w, LPARAM l) {
    if (message == WM_MOUSEACTIVATE)
        return MA_NOACTIVATE;
    if (message == WM_ERASEBKGND)
        return 1;
    return DefWindowProcW(window, message, w, l);
}
} // namespace
bool Backdrop::Create(HINSTANCE instance) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof wc;
    wc.lpfnWndProc = Procedure;
    wc.hInstance = instance;
    wc.lpszClassName = className;
    RegisterClassExW(&wc);
    window = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, className, L"", WS_POPUP, 0, 0, W, H, nullptr, nullptr, instance, nullptr);
    if (!window)
        return false;
    using Set = BOOL(WINAPI*)(HWND, CompositionData*);
    const auto set = reinterpret_cast<Set>(reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute")));
    AccentPolicy policy{3, 0, 0, 0}; // blur behind
    CompositionData data{19, &policy, sizeof policy};
    return set && set(window, &data);
}
void Backdrop::Shape(float scale) {
    // two pixels inside the outline of the frame
    static constexpr float outline[8][2] = {{16, 2}, {1111, 2}, {1125, 16}, {1125, 720}, {1111, 734}, {16, 734}, {2, 720}, {2, 16}};
    POINT points[8];
    for (int n = 0; n < 8; ++n)
        points[n] = {LONG(outline[n][0] * scale + .5f), LONG(outline[n][1] * scale + .5f)};
    if (HRGN region = CreatePolygonRgn(points, 8, WINDING); region && !SetWindowRgn(window, region, TRUE))
        DeleteObject(region);
}
void Backdrop::Move(HWND menu, HWND blur, int x, int y, int width, int height) {
    HDWP batch = BeginDeferWindowPos(2);
    const UINT flags = SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER;
    if (batch) batch = DeferWindowPos(batch, menu, nullptr, x, y, width, height, flags);
    if (batch && blur) batch = DeferWindowPos(batch, blur, nullptr, x, y, width, height, flags);
    if (!batch || !EndDeferWindowPos(batch)) {
        SetWindowPos(menu, nullptr, x, y, width, height, flags);
        if (blur) SetWindowPos(blur, nullptr, x, y, width, height, flags);
    }
}
Backdrop::~Backdrop() {
    if (window)
        DestroyWindow(window);
}
} // namespace studio::win32
