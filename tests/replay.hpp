#pragma once
// Scripted tour through the menu with real mouse and key events. Positions are menu pixels.
#include "../src/ui/screen.hpp"
#include <iterator>

namespace tests {
using namespace studio;
struct Event {
    float x, y;
    float dx = 0, dy = 0;   // drag while the button is down
    float notch = 0;        // wheel instead of a click
    ImGuiKey key = ImGuiKey_None;
};
inline constexpr Event tour[] = {
    {400, 200},                         // Skip Teammates
    {470, 270},                         // Prefer Center
    {326, 354, 136},                    // Detection Radius
    {540, 388},                         // Target Priority opens
    {520, 457},                         // second option
    {1000, 243},                        // Target Highlight
    {878, 440, -112},                   // Profile Strength
    {1014, 205, 0, 0, 0, ImGuiKey_K},   // Activation Key
    {1035, 39},                         // night
    {981, 39},                          // accent picker opens
    {950, 210, 84, -70},                // saturation and value
    {1070, 150, 0, 44},                 // hue
    {600, 27},                          // closes
    {96, 420, 0, 0, -1},                // wheel turns
    {96, 420, 0, 0, -1},
    {96, 420, 0, 0, 1},
    {96, 420, 0, 0, 1},
    {80, 290},                          // Visuals
    {531, 40},                          // World
    {90, 500},                          // Misc
    {100, 400},                         // Movement
    {50, 200},                          // Combat
    {1077, 39},                         // day
};
inline constexpr float beat = .8f;
inline constexpr int endFrame = int((std::size(tour) * beat + .5f) * 60);
inline constexpr int expectedActions = 19; // exactly what the tour above triggers

struct Route {
    void step(Screen&, ImGuiIO& io, float time) const {
        const int i = std::min(int(time / beat), int(std::size(tour)) - 1);
        const float t = time - i * beat;
        const Event& e = tour[i];
        const Event& p = tour[std::max(0, i - 1)];
        auto ease = [](float x) { x = sat(x); return x * x * (3 - 2 * x); };
        const float k = ease(t / .37f), u = ease((t - .45f) / .22f);
        const float x = lerp(p.x + p.dx, e.x, k) + u * e.dx, y = lerp(p.y + p.dy, e.y, k) + u * e.dy;
        io.AddMousePosEvent(x, y - std::sin(k * 3.1415926f) * 8);
        const bool now = t >= .43f && t < .43f + 1 / 59.f;
        io.AddMouseButtonEvent(0, e.notch == 0 && t >= .43f && t < .7f);
        if (now && e.notch != 0)
            io.AddMouseWheelEvent(0, e.notch);
        if (e.key != ImGuiKey_None)
            io.AddKeyEvent(e.key, t >= .7f && t < .76f);
    }
};
// Every frame has to be drawable and every value in range.
inline bool check(const Screen& m, int) {
    bool good = m.dl && m.dl->VtxBuffer.Size > 0 && std::isfinite(m.turn) && m.turn >= -.01f && m.turn <= 3.01f && m.page >= 0 && m.page < 8 && m.sub >= 0 && m.sub < 3;
    good = good && m.pageOpacity() >= 0 && m.pageOpacity() <= 1 && m.day >= 0 && m.day <= 1;
    for (const auto& [id, s] : m.states)
        good = good && std::isfinite(s.value) && s.value >= -.001f && s.value <= 1.001f && s.lit >= 0 && s.lit <= 1;
    return good;
}
// Repeats real presses before the first animation has finished. Only in --input-test.
inline constexpr int extraFrames = 260, extraActions = 5;
struct Interrupt {
    bool before = false;
    int actions = 0;
};
inline Interrupt watched;
inline void interrupt(Screen& m, ImGuiIO& io, int frame) {
    const int id = Controls::identity(0, 0, 1);
    V at{400, 200};
    bool down = false;
    if (frame == 0) {
        m.show(0, 0);
        m.dismiss();
        m.turnGoal = 0;
    }
    if (frame == 60) {
        watched.before = m.state(id).on;
        watched.actions = m.actions;
    }
    if (frame >= 60 && frame < 100)             // twice within five frames: back to the first state
        down = frame == 65 || frame == 70;
    else if (frame >= 100 && frame < 160) {     // second page before the first one has faded in
        at = frame < 110 ? V{80, 290} : V{90, 500};
        down = frame == 105 || frame == 112;
    } else if (frame >= 160 && frame < 200) {   // turn there and back
        at = {96, 420};
        if (frame == 162 || frame == 166)
            io.AddMouseWheelEvent(0, frame == 162 ? -1.f : 1.f);
    } else if (frame >= 200) {
        at = {50, 200};
        down = frame == 205;
    }
    io.AddMousePosEvent(at.x, at.y);
    io.AddMouseButtonEvent(0, down);
}
inline bool settled(Screen& m) {
    return m.state(Controls::identity(0, 0, 1)).on == watched.before && m.actions == watched.actions + extraActions && m.page == 0 && m.pageOpacity() == 1 && m.turn == 0 && !m.busy();
}
} // namespace tests
