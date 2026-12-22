#include "../platform/dx11/crystal.hpp"
#include "../platform/dx11/render.hpp"
#include "../platform/win32/backdrop.hpp"
#include "../ui/screen.hpp"
#include "../../tests/reference.hpp"
#include "../../tests/replay.hpp"

#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <span>
#include <string>
#include <string_view>
#include <windows.h>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
namespace {
using namespace studio;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(hwnd, msg, wp, lp))
        return 1;
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    if (msg == WM_SYSCOMMAND && (wp & 0xfff0) == SC_KEYMENU) // Alt and F10 would halt the menu
        return 0;
    return DefWindowProcW(hwnd, msg, wp, lp);
}
std::span<const std::byte> Resource(HINSTANCE instance, int id) {
    HRSRC info = FindResourceW(instance, MAKEINTRESOURCEW(id), RT_RCDATA);
    const void* data = info ? LockResource(LoadResource(instance, info)) : nullptr;
    return data ? std::span(static_cast<const std::byte*>(data), SizeofResource(instance, info)) : std::span<const std::byte>{};
}
// Glyphs and icons are drawn at the size they are shown, so every scale stays sharp.
bool LoadFonts(HINSTANCE instance, Kit& kit, float scale) {
    auto& atlas = *ImGui::GetIO().Fonts;
    studio::Kit::Fonts fonts;
    for (int n = 0; n < studio::faces; ++n)
        fonts[n] = Resource(instance, 101 + n);
    atlas.Clear();
    return kit.build(atlas, fonts, scale);
}

int Run(HINSTANCE instance, std::wstring_view command) {
    const std::wstring_view mode = command.substr(0, command.find(L' '));
    const bool replay = mode == L"--replay", capture = mode == L"--capture", smoke = mode == L"--smoke";
    const bool inputs = mode == L"--input-test", compare = mode == L"--compare";
    const bool test = replay || capture || smoke || inputs || compare;
    tests::Reference reference;
    if (compare && !reference.open(command.substr(std::min(command.size(), mode.size() + 1))))
        return 14;
    ImGui_ImplWin32_EnableDpiAwareness();
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = L"StrataPreview";
    if (!RegisterClassExW(&wc))
        return 1;
    win32::Backdrop blur;
    const bool blurred = !test && blur.Create(instance);
    int left = (GetSystemMetrics(SM_CXSCREEN) - W) / 2, top = (GetSystemMetrics(SM_CYSCREEN) - H) / 2;
    HWND hwnd = CreateWindowExW(test ? 0 : WS_EX_NOREDIRECTIONBITMAP | WS_EX_APPWINDOW, wc.lpszClassName, L"Strata",
        WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU, left, top, W, H, blurred ? blur.Window() : nullptr, nullptr, instance, nullptr);
    if (!hwnd)
        return 1;
    ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.IniFilename = io.LogFilename = nullptr;
    Kit kit;
    dx11::Crystal crystal;
    if (!LoadFonts(instance, kit, 1))
        return 3;
    if (!ImGui_ImplWin32_Init(hwnd))
        return 4;
    dx11::Render render;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> picture;
    // Everything that lives on the graphics device. Done once more if Windows takes the device away.
    const auto start = [&] {
        if (!render.Init(hwnd, !test))
            return 2;
        if (!ImGui_ImplDX11_Init(render.device.Get(), render.context.Get()))
            return 4;
        if (!crystal.Load(render.device.Get(), Resource(instance, 111), Resource(instance, 112), Resource(instance, 113)))
            return 5;
        kit.glass = reinterpret_cast<ImTextureID>(crystal.View());
        if (test && dx11::Picture(render.device.Get(), std::filesystem::path("reference/backdrop.png"), picture.ReleaseAndGetAddressOf()))
            kit.backdrop = reinterpret_cast<ImTextureID>(picture.Get());
        return 0;
    };
    const auto restart = [&] {
        ImGui_ImplDX11_Shutdown();
        picture.Reset();
        crystal = {};
        render.Release();
        return start();
    };
    if (const int failed = start())
        return failed;
    kit.smooth = dx11::Crystal::Smooth;
    kit.renderer = &crystal;

    Screen menu(kit);
    tests::Route route;
    std::ofstream trace;
    if (inputs) {
        std::filesystem::create_directories("work");
        trace.open("work/input.csv");
        trace << "frame,page,sub,actions,list,picker,held,opacity,turn,accent,night,vertices\n";
    }
    if (capture)
        std::filesystem::create_directories("work/previews");
    bool running = true, moving = false, away = false;
    int lost = 0;
    float zoom = 1, scale = 1, resting = 0, previous = 0;
    POINT offset{};
    int status = 0;
    for (int i = 0; running && !menu.close && (!test || i < 100000); ++i) {
        float time = i / 60.f;
        if (compare) {
            if (i >= reference.last)
                break;
            time = i / tests::Reference::rate;
        } else if (test && i >= tests::endFrame + (inputs ? tests::extraFrames : 0))
            break;
        if (!test && !away && !render.Wait()) {
            status = 8;
            break;
        }
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT)
                running = false;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (!running)
            break;
        if (!test && IsIconic(hwnd)) {
            if (blurred && !away) blur.Show(false);
            away = true;
            WaitMessage();
            continue;
        }
        if (away) { // no picture was shown meanwhile, so there is none to wait for
            if (blurred) blur.Show(true);
            away = false;
        }
        if (inputs && i == tests::endFrame && (status = restart()) != 0)
            break;
        if (!test) {
            // Take the new size at once, then draw text and icons anew for it.
            resting += io.DeltaTime;
            if (std::fabs(zoom - scale) > .001f && !io.MouseDown[0]) {
                scale = zoom;
                RECT rect{};
                GetWindowRect(hwnd, &rect);
                const int width = int(W * scale + .5f), height = int(H * scale + .5f);
                if (blurred) blur.Shape(scale);
                win32::Backdrop::Move(hwnd, blurred ? blur.Window() : nullptr, rect.left, rect.top, width, height);
                if (!render.Resize(width, height)) {
                    status = 18;
                    break;
                }
            }
            if (resting > .25f && std::fabs(kit.density - scale) > .001f) {
                ImGui_ImplDX11_InvalidateDeviceObjects();
                if (!LoadFonts(instance, kit, scale)) {
                    status = 3;
                    break;
                }
            }
        }
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        if (test) {
            io.DeltaTime = i ? std::max(.0001f, time - previous) : 1.f / 60;
            previous = time;
            io.DisplaySize = {float(W), float(H)};
            io.MouseDrawCursor = replay;
            io.ConfigInputTrickleEventQueue = false;
            io.ClearEventsQueue();
            io.AddFocusEvent(true);
            if (compare)
                reference.step(menu, io, i);
            else if (inputs && i >= tests::endFrame)
                tests::interrupt(menu, io, i - tests::endFrame);
            else
                route.step(menu, io, time);
        }
        ImGui::NewFrame();
        if (!test && io.KeyCtrl && io.MouseWheel != 0) {
            zoom = std::clamp(zoom + io.MouseWheel * .05f, .7f, 1.5f);
            resting = 0;
        }
        menu.draw({0, 0}, scale);
        ImGui::Render();
        const auto light = menu.light();
        crystal.Light(render.context.Get(), light.angle, light.night, light.accent);
        if (inputs)
            trace << i << ',' << menu.page << ',' << menu.sub << ',' << menu.actions << ',' << menu.list.owner << ',' << menu.picker.owner << ',' << menu.held << ','
                  << menu.pageOpacity() << ',' << menu.turn << ',' << menu.accentColour() << ',' << light.night << ',' << menu.dl->VtxBuffer.Size << '\n';
        if (test) {
            if (!compare && !tests::check(menu, i)) {
                status = 10000 + i;
                break;
            }
            if (compare && !reference.wanted(i))
                continue;
            if (replay || compare) {
                render.Draw();
                if (!render.Capture(0, 0, W, H)) {
                    status = 6;
                    break;
                }
            } else if (i % 60 == 30 || i == 0) {
                render.Draw();
                if (capture && !render.Capture(0, 0, W, H, std::filesystem::path("work/previews") / (std::to_string(i) + ".png")))
                    status = 7;
            }
        } else {
            if (menu.drag) {
                RECT rect{};
                GetWindowRect(hwnd, &rect);
                GetCursorPos(&offset);
                offset.x -= rect.left;
                offset.y -= rect.top;
                moving = true;
            }
            if (!io.MouseDown[0])
                moving = false;
            if (moving) {
                POINT p{};
                GetCursorPos(&p);
                win32::Backdrop::Move(hwnd, blurred ? blur.Window() : nullptr, p.x - offset.x, p.y - offset.y, int(W * scale + .5f), int(H * scale + .5f));
            }
            render.Draw();
            if (render.Present())
                lost = 0;
            else if (++lost > 3 || (status = restart()) != 0) {
                status = 8;
                break;
            }
            if (!i) {
                if (blurred) {
                    blur.Shape(scale);
                    win32::Backdrop::Move(hwnd, blur.Window(), left, top, W, H);
                    blur.Show(true);
                }
                ShowWindow(hwnd, SW_SHOW);
            }
        }
    }
    if (test && !compare && !status && (menu.actions != tests::expectedActions + (inputs ? tests::extraActions : 0) || menu.close))
        status = 17;
    if (inputs && !status && !tests::settled(menu))
        status = 19;
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    if (IsWindow(hwnd))
        DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName, instance);
    return status;
}
} // namespace
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR args, int) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
        return 1;
    const int result = Run(instance, args);
    CoUninitialize();
    return result;
}
