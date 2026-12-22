#include "screen.hpp"

namespace studio {
void Screen::show(int toPage, int toSub) {
    if (toPage == page && toSub == sub)
        return;
    page = toPage;
    sub = toSub;
    leaving = true;
    dismiss();
}
Screen::Light Screen::light() const {
    return {clock / motion::drift * 6.2831853f - motion::driftStart, 1 - day, accentColour()};
}
void Screen::animate() {
    clock = std::fmod(clock + dt, motion::drift);
    chase(theme, dark ? 1.f : 0.f, motion::theme);
    day = 1 - theme;
    const C lit = accentColour();
    const auto strength = [&](int shift) { return 255 * std::pow((lit >> shift & 255) / 255.f, 2.2f); };
    glow = colour(strength(0), strength(8), strength(16));
    for (int n = 0; n < 3; ++n)
        chase(tabLight[n], n == sub ? 1.f : 0.f, motion::tab);
    float left = dt;
    if (leaving) {
        const float used = std::min(left, visible * motion::pageOut);
        visible -= used / motion::pageOut;
        left -= used;
        if (visible <= .0001f) {
            visible = 0;
            leaving = false;
            shownPage = page;
            shownSub = sub;
        }
    }
    if (!leaving)
        visible = std::min(1.f, visible + left / motion::pageIn);
}
void Screen::wordmark() {
    const C c = accentColour();
    const auto place = [&](ink::Name name, float dx, float dy, C tone) {
        const auto& m = kit->ink.mask[name];
        dl->PrimReserve(6, 4);
        dl->PrimRectUV({m.x + dx, m.y + dy}, {m.x + m.w + dx, m.y + m.h + dy}, m.from, m.to, tone);
    };
    place(ink::wordmarkGlow, 0, 0, fade(c, lerp(.21f, .04f, day)));
    place(ink::wordmark, .45f, .79f, fade(black, .28f));
    // brightness of the metal over the height, in rows of the recording
    static constexpr float rows[][2] = {{19.f, 1.f}, {21.5f, 1.f}, {22.5f, .97f}, {23.5f, .9f}, {24.5f, .86f}, {25.5f, .845f}, {26.5f, .835f}, {27.5f, .85f}, {28.5f, .91f}, {29.5f, .95f}, {30.5f, .94f},
        {31.5f, .96f}, {32.5f, .95f}, {33.5f, .94f}, {34.5f, .875f}, {35.5f, .845f}, {36.5f, .87f}, {37.5f, .87f}, {38.5f, .825f}, {39.5f, .86f}, {42.f, .86f}};
    constexpr int count = int(std::size(rows));
    const auto& m = kit->ink.mask[ink::wordmark];
    const bool flat = (c & 0xffffff) == 0;
    dl->PrimReserve((count - 1) * 6, count * 2);
    const auto base = dl->_VtxCurrentIdx;
    for (int i = 0; i < count; ++i) {
        const float y = std::clamp((rows[i][0] - .25f) / .75f, m.y, m.y + m.h), v = lerp(m.from.y, m.to.y, (y - m.y) / m.h);
        const C tone = flat ? rgb(0x020202) : mix(black, c, rows[i][1]);
        dl->PrimWriteVtx({m.x, y}, {m.from.x, v}, tone);
        dl->PrimWriteVtx({m.x + m.w, y}, {m.to.x, v}, tone);
    }
    for (int i = 0; i + 1 < count; ++i)
        for (int n : {0, 1, 3, 0, 3, 2})
            dl->PrimWriteIdx(ImDrawIdx(base + 2 * i + n));
}
void Screen::header() {
    using namespace layout;
    const float edge = layout::header;
    // The title bar is a sheet of its own and ends where the glass of the frame begins.
    const V sheet[] = {{25, 11.95f}, {1101, 11.95f}, {1104.7f, 15.6f}, {1105.3f, 18.5f}, {1108.7f, 22.6f}, {1108.7f, edge}, {16.9f, edge}, {16.9f, 23}, {20.2f, 20}, {21.3f, 16.3f}};
    fill(sheet, 10, overlay(.70f, {3.1f, 3.9f, 3.6f}, .845f, {22, 22, 22}));
    const float gleamDay = lerp(1.f, .75f, day) / 100;
    for (std::size_t n = 0; n + 1 < std::size(gleam); ++n)
        for (int row = 0; row < 3; ++row) {
            const auto tone = [&](std::size_t k, int r) { return gray(255, gleam[k][1] * gleamRow[r][1] * gleamDay); };
            slab(gleam[n][0], gleamRow[row][0], gleam[n + 1][0], gleamRow[row + 1][0], tone(n, row), tone(n + 1, row), tone(n + 1, row + 1), tone(n, row + 1));
        }
    box(16.9f, 23, 19.3f, edge, gray(255, lerp(.03f, .045f, day)));
    box(1106.6f, 23, 1108.7f, edge, gray(255, lerp(.02f, .12f, day)));
    for (int row = 0; row < 4; ++row)
        for (int n = 0; n < 27; ++n) {
            const auto tone = [&](int k) { return gray(255, layout::edge[row][k] / 255.f * lerp(1.f, edgeDay[k] / 100.f, day)); };
            const float x = edgeFirst + edgeStep * n, y = edge - 4 + row;
            slab(x, y, x + edgeStep, y + 1, tone(n), tone(n + 1), tone(n + 1), tone(n));
        }
    box(16, edge, W - 16, edge + 1, gray(255, lerp(.165f, .25f, day)));
    box(16, edge + 1, W - 16, edge + 2, gray(255, lerp(.06f, .03f, day)));
    box(wordmarkLine, 17, wordmarkLine + 1, 61.6f, gray(255, lerp(.265f, .14f, day)));
    wordmark();
    static constexpr ink::Name icons[] = {ink::crosshair, ink::pointer, ink::funnel};
    for (int n = 0; n < 3; ++n) {
        const auto& b = tabs[n];
        if (click(b.x, b.y, b.w, b.h))
            secondary(n);
        sprite(n == 2 ? glass::tab_off2 : glass::tab_off, n ? 0 : tabs[0].x - tabs[1].x);
        sprite(n ? glass::tab_on2 : glass::tab_on, b.x - tabs[0].x, 0, tabLight[n]);
        const std::string_view name = content::pages[page].tabs[n];
        const float w = width(label, name), at = b.x + b.w * .5f - (28.95f + w) * .5f + 9.33f;
        icon(icons[n], n == 2 ? at + .6f : at, n == 2 ? 39.1f : 39.4f, white);
        text(label, std::round(at + 19.72f), 45, name);
    }
    if (click(swatch.x, swatch.y, swatch.w, swatch.h))
        pick(0, 981.5f, swatch.y, swatch.y + swatch.h);
    sprite(glass::swatch);
    chase(swatchHover, hot(swatch.x, swatch.y, swatch.w, swatch.h) ? 1.f : 0.f, motion::hoverRim);
    rim(swatch.x, swatch.y, swatch.x + swatch.w, swatch.y + swatch.h, 7.3f, swatchHover * .13f + (picker.owner == 0 ? picker.shown() * .25f : 0.f), rimTone());
    disc(981.5f, 38.9f, 14.4f, gray(0, .3f));
    disc(981.5f, 38.9f, 12.f, accentColour());
    if (click(themeSwitch.x, themeSwitch.y, themeSwitch.w, themeSwitch.h)) // moon on the left, sun on the right
        dark = mouse.x < themeSwitch.x + themeSwitch.w * .5f;
    sprite(glass::theme_switch);
    const C lit = mix(black, accentColour(), .83f), rest = gray(129);
    icon(ink::moon, 1035.3f, 38.5f, mix(rest, lit, theme));
    icon(ink::sun, 1076.9f, 39.1f, mix(gray(245), gray(150), theme));
}
void Screen::contents() {
    const auto& sheet = content::pages[shownPage].sheets[shownSub];
    inkFade = visible;
    glassFade = stacked(visible, motion::stackControls);
    const bool keep = allow;
    allow = allow && !leaving;
    int titleNumber = 0;
    for (const auto& group : content::plan(sheet))
        pane(group.place, sheet.titles[titleNumber++]);
    const bool own = sheet.plan == Sheet::combat;
    for (const auto& group : content::plan(sheet)) {
        const auto& f = layout::frames[group.place];
        for (int n = 0; n < group.count; ++n) {
            const int at = group.first + n, id = identity(shownPage, shownSub, at);
            row(id, sheet.labels[at], f, own, own ? item(id).y : f.first + n * f.pitch);
        }
    }
    allow = keep;
    inkFade = glassFade = 1;
}
void Screen::draw(V origin, float scale) {
    const auto& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(origin);
    ImGui::SetNextWindowSize({W * scale, H * scale});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, {1, 1});
    ImGui::Begin(name, nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoNav);
    dl = ImGui::GetWindowDrawList();
    unit = scale;
    dt = std::clamp(io.DeltaTime, 0.f, .1f);
    const bool inside = ImGui::IsMousePosValid() && (held >= 0 || picker.drag || ImGui::IsWindowHovered());
    mouse = inside ? V{(io.MousePos.x - origin.x) / scale, (io.MousePos.y - origin.y) / scale} : V{-1e5f, -1e5f};
    if (!ImGui::IsMouseDown(0))
        held = -1;
    engaged = held >= 0;
    taken = false;
    if (listening >= 0 && ImGui::IsMouseClicked(0)) { // a press ends the waiting and does nothing else
        listening = -1;
        taken = true;
    }
    animate();

    // Record in menu pixels, then move and scale everything at once.
    if (kit->smooth)
        dl->AddCallback(kit->smooth, kit->renderer);
    dl->PushClipRect({0, 0}, {float(W), float(H)});
    dl->_FringeScale = 1 / scale;
    const int firstVertex = dl->VtxBuffer.Size, firstCommand = dl->CmdBuffer.Size - 1;

    const bool blocked = busy(), hidden = covered();
    allow = !blocked && !hidden && listening < 0;
    const int before = actions;
    body();
    thrown();
    frame();
    rings();
    if (const int hit = wheel(page); hit >= 0)
        go(hit);
    header();
    drag = allow && !taken && actions == before && hot(0, 0, W, layout::header) && ImGui::IsMouseClicked(0);
    if (listening >= 0 && !hidden)
        allow = true;
    contents();
    allow = true;
    popups(blocked && ImGui::IsMouseClicked(0));
    if (wantsKeys())
        ImGui::SetNextFrameWantCaptureKeyboard(true);
    // Escape belongs to the menu only while it has the focus and nothing else is being edited.
    if (ImGui::IsKeyPressed(ImGuiKey_Escape, false) && ImGui::IsWindowFocused() && !ImGui::IsAnyItemActive() && listening < 0 && actions == before) {
        if (blocked)
            dismiss();
        else
            close = true;
    }

    for (int n = firstVertex; n < dl->VtxBuffer.Size; ++n) {
        auto& p = dl->VtxBuffer[n].pos;
        p = {origin.x + p.x * scale, origin.y + p.y * scale};
    }
    for (int n = firstCommand; n < dl->CmdBuffer.Size; ++n) {
        auto& c = dl->CmdBuffer[n].ClipRect;
        c = {origin.x + c.x * scale, origin.y + c.y * scale, origin.x + c.z * scale, origin.y + c.w * scale};
    }
    dl->_FringeScale = 1;
    dl->PopClipRect();
    if (kit->smooth)
        dl->AddCallback(ImDrawCallback_ResetRenderState, nullptr);
    ImGui::End();
    ImGui::PopStyleVar(3);
}
} // namespace studio
