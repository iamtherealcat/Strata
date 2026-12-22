#pragma once
// Check box, slider, drop-down, key button and colour button.
#include "../config/content.hpp"
#include "wheel.hpp"
#include <unordered_map>
#include <vector>

namespace studio {
inline std::vector<std::string> split(std::string_view s) {
    std::vector<std::string> out;
    for (std::size_t at = 0;;) {
        const auto end = s.find('|', at);
        out.emplace_back(s.substr(at, end - at));
        if (end == s.npos)
            return out;
        at = end + 1;
    }
}
struct Colour {
    float h = .9166f, s = 0, v = 1; // the hue is kept while the colour is black or white
    C rgb() const {
        float r, g, b;
        ImGui::ColorConvertHSVtoRGB(h, s, v, r, g, b);
        return IM_COL32(int(r * 255 + .5f), int(g * 255 + .5f), int(b * 255 + .5f), 255);
    }
    void set(C c) {
        float hue, sat, val;
        ImGui::ColorConvertRGBtoHSV((c & 255) / 255.f, (c >> 8 & 255) / 255.f, (c >> 16 & 255) / 255.f, hue, sat, val);
        v = val;
        if (val > 0) s = sat;
        if (val > 0 && sat > 0) h = hue;
    }
};
struct State {
    bool ready = false, on = false;
    float value = 0, goal = 0;      // slider 0 ... 1; the shown value follows the goal
    int index = 0;
    std::string key;
    Colour tint;
    float lit = 0, hover = 0, flip = 0, wait = 0;
};

struct Controls : Wheel {
    using Wheel::Wheel;
    std::unordered_map<int, State> states;
    Colour accent;
    int held = -1;                  // slider below the pressed button
    int listening = -1;             // key button that waits for a key
    struct List {
        int owner = -1;
        bool open = false, up = false;
        float p = 0, x = 0, y = 0, w = 0;
        std::vector<std::string> rows;
        float shown() const { return 1 - (1 - p) * (1 - p); }
    } list;
    struct Picker {
        int owner = -1;             // 0 = accent of the menu, otherwise the colour button
        bool open = false, below = true;
        float p = 0, x = 0, y = 0, arrow = 0;
        int drag = 0, edit = 0;     // 1 square, 2 hue / 1 hex, 2 ... 4 channels
        std::string typed;
        bool fresh = false;
        float shown() const { return 1 - (1 - p) * (1 - p); }
    } picker;

    C accentColour() const { return accent.rgb(); }
    static int identity(int page, int sheet, int row) { return 1 + page * 1000 + sheet * 100 + row; }
    static const Item& item(int id) {
        const int n = (id - 1) % 100, sheet = (id - 1) / 100 % 10, page = (id - 1) / 1000;
        if (id - 1 < 100)
            return content::combat[n];
        if (page == 1 && sheet == 0 && n == 2)
            return content::displayDistance;
        return n == 13 && content::pages[page].sheets[sheet].plan != Sheet::splitTall ? content::halfDelay : content::common[n];
    }
    State& state(int id) {
        auto& s = states[id];
        if (!s.ready) {
            const auto& i = item(id);
            s.ready = true;
            s.on = i.kind == Kind::check && i.value > 0;
            s.lit = s.on;
            s.goal = s.value = i.kind == Kind::slider ? (i.value - i.low) / (i.high - i.low) : 0;
            s.index = i.kind == Kind::choice ? int(i.value) : 0;
            s.key = i.kind == Kind::key ? i.text : "";
            s.tint.set(studio::rgb(0x04a6fb));
        }
        return s;
    }

    // ---- shared looks
    // The light on the rims has the colour of the accent, but never makes the glass darker.
    C rimTone() const { return mix(gray(110), accentColour(), accent.v * 2.3f); }
    // Soft line of light on the crystal edge of a control: 3 px wide, strongest 1 ... 3 px inside the outline
    void rim(float x0, float y0, float x1, float y1, float cut, float amount, C tone) {
        if (amount < .003f) return;
        const C c = fade(tone, amount), none = c & 0xffffff;
        auto line = [&](float d) { return Cut(x0 + d, y0 + d, x1 - d, y1 - d, std::max(.05f, cut - d * .586f)); };
        band(line(-.2f), line(.8f), [&](V, float t) { return t < .5f ? none : c; });
        band(line(.8f), line(2.8f), [&](V, float) { return c; });
        band(line(2.8f), line(4.3f), [&](V, float t) { return t < .5f ? c : none; });
    }
    // Plain dark box with a polished edge, used by everything that opens
    static C across(C leftTop, C rightTop, C rightBottom, C leftBottom, float u, float v) { return mix(mix(leftTop, rightTop, u), mix(leftBottom, rightBottom, u), v); }
    void casing(float x0, float y0, float x1, float y1, float cut, float light, C leftTop, C rightTop, C rightBottom, C leftBottom, bool hollow = false) {
        const float w = x1 - x0, h = y1 - y0;
        cut = std::min(cut, std::min(w, h) * .5f - .1f);
        auto inset = [&](float d) { const float i = std::min(d, h * .5f - .05f); return Cut(x0 + i, y0 + i, x1 - i, y1 - i, std::max(.05f, cut - i * .586f)); };
        auto level = [&](float value) {
            return [=, this](V p, float) {
                float r = 1, b = 1;
                const float fx = (p.x - x0) / w;
                auto bump = [&](float from, float to) { return sat((fx - from) / .07f) * sat((to - fx) / .07f); };
                if (p.y < y0 + 7) {
                    const float warm = bump(.26f, .53f), cold = bump(.52f, .94f);
                    r = 1 + .13f * warm - .17f * cold;
                    b = 1 - .14f * warm + .22f * cold;
                } else if (p.y > y1 - 7) {
                    const float cold = bump(.08f, .40f), warm = bump(.38f, .70f);
                    r = 1 - .03f * cold + .03f * warm;
                    b = 1 + .04f * cold - .06f * warm;
                }
                return colour(value * r * light, value * (r + b) * .5f * light, value * b * light);
            };
        };
        auto between = [&](float a, float b, float outside, float inside) {
            auto outer = level(outside), inner = level(inside);
            band(inset(a), inset(b), [&](V p, float t) { return t < .5f ? outer(p, t) : inner(p, t); });
        };
        if (!hollow)
            shade(inset(5.3f).p, 8, [&](V p) { return across(leftTop, rightTop, rightBottom, leftBottom, (p.x - x0) / w, (p.y - y0) / h); });
        const float soft = .5f / unit;
        auto edge = level(178);
        band(inset(-soft), inset(soft), [&](V p, float t) { return t < .5f ? edge(p, t) & 0xffffff : edge(p, t); });
        between(soft, 1.9f, 178, 170);
        between(1.9f, 2.7f, 170, 118);
        between(2.7f, 4.4f, 118, 101);
        between(4.4f, 5.4f, 101, 46);
    }

    // ---- rows
    void row(int id, std::string_view name, const layout::Frame& f, bool own, float y) {
        const auto& i = item(id);
        auto& s = state(id);
        const float reach = own ? 17.f : std::min(18.f, f.pitch * .5f);
        switch (i.kind) {
        case Kind::check: check(s, f, y, reach, own && f.x0 < 400 ? .2f : 0.f); break;
        case Kind::slider: slider(id, i, s, f, y); break;
        case Kind::choice: choice(id, i, s, f, own, y); break;
        case Kind::key: key(id, s, f, own ? y : y - .1f, y); break;
        case Kind::colour: swatchButton(id, s, f, own, own ? y : y - 1.57f); break;
        }
        text(label, f.label, std::round(i.kind == Kind::slider ? y - 1.17f : y + 5.5f), name);
    }

  private:
    static constexpr float touch = 14; // fields react inside their glass edge
    void check(State& s, const layout::Frame& f, float y, float reach, float dx) {
        const float x = f.right - 14.8f + dx;
        const bool over = hot(f.label - 6, y - reach, f.right - f.label + 10, 2 * reach);
        if (over && click(f.label - 6, y - reach, f.right - f.label + 10, 2 * reach))
            s.on = !s.on;
        chase(s.lit, s.on ? 1.f : 0.f, motion::control);
        chase(s.hover, over && !s.on ? 1.f : 0.f, motion::hoverRim);
        sprite(glass::check_off, x - 1061.65f, y - 611.4f);
        rim(x - 14.7f, y - 14.7f, x + 14.7f, y + 14.7f, 5.3f, s.hover * .05f * (1 - s.lit), white);
        sprite(glass::check_on, x - 599.3f, y - 165.5f, stacked(s.lit, motion::stackCheck));
        if (s.lit > .002f)
            icon(ink::check, x + .3f, y + .3f, fade(white, s.lit), .22f);
    }
    void slider(int id, const Item& i, State& s, const layout::Frame& f, float y) {
        const float c = y + 13.08f, inset = 13.3f, first = f.left + inset, span = f.right - f.left - 2 * inset;
        const float below = f.pitch > 0 && f.pitch < 40 ? 8.f : 11.f; // dense rows: the control below begins earlier
        if (click(f.left - 4, c - 11, f.right - f.left + 8, 11 + below))
            held = id;
        if (held == id)
            s.goal = sat((mouse.x - 1.3f - first) / span);
        chase(s.value, s.goal, motion::slider);
        const float x = first + span * s.value, top = c - 9.95f;
        piece(glass::track_off, 5, 0, 13, 23, x, top, f.right - 9.1f, top + 23);
        piece(glass::track_off, 13, 0, 28, 23, f.right - 9.1f, top, f.right + 5.9f, top + 23);
        const float cap = std::min(f.left + 17.8f, x);
        piece(glass::track_on, 0, 0, 24 - (f.left + 17.8f - cap), 23, f.left - 6.2f, top, cap, top + 23);
        piece(glass::track_on, 24, 0, 44, 23, cap, top, x, top + 23);
        sprite(glass::knob, x - 284.2f, c + .2f - 555.85f);
        const std::string value = number(i.low + (i.high - i.low) * s.value, i.text);
        text(label, std::floor(f.right) - width(label, value), std::round(y - 1.17f), value);
    }
    void choice(int id, const Item& i, State& s, const layout::Frame& f, bool own, float y) {
        const float x1 = f.right, x0 = x1 - f.field, y0 = y - 15.95f, y1 = y + 15.95f;
        const bool mine = list.owner == id, over = hot(x0, y - touch, x1 - x0, 2 * touch) || (mine && list.open);
        if (click(x0, y - touch, x1 - x0, 2 * touch))
            unfold(id, x0, x1, y0, y1, i.text);
        chase(s.hover, over ? 1.f : 0.f, motion::hoverRim);
        const bool open = mine && list.open;
        chase(s.flip, open ? 1.f : 0.f, open ? motion::chevronOpen : motion::chevronClose);
        if (own && f.x0 > 400)
            sprite(glass::dropdown_wide, x1 - 1076.4f, y - 167.45f);
        else
            stretchX(glass::dropdown, 70, 60, x0 - 3, x1 + 4.9f, y - 19.65f);
        rim(x0, y0, x1, y1, 7, s.hover * .13f, rimTone());
        if (const float shown = mine ? list.shown() : 0; shown > 0) {
            const float keep = inkFade;
            inkFade *= shown;
            casing(x0, y0, x1, y1, 7.3f, 1.06f, gray(46), gray(33), gray(31), gray(43));
            inkFade = keep;
        }
        const auto options = split(i.text);
        text(field, std::round(x0 + 13.5f), std::round(y + 5.5f) - 1, options[s.index % options.size()]);
        arrow(x1 - 16, y, 1 - 2 * s.flip);
    }
    // The stroke keeps its width while it turns over: only the height changes.
    void arrow(float x, float y, float height) {
        const V points[3] = {{x - 4.93f, y - 2.49f * height}, {x, y + 2.49f * height}, {x + 4.93f, y - 2.49f * height}};
        const C c = fade(gray(238), inkFade);
        dl->AddPolyline(points, 3, c, 0, 2.f);
        for (int n : {0, 2})
            dl->AddCircleFilled(points[n], 1.f, c, 12);
    }
    void key(int id, State& s, const layout::Frame& f, float y, float rowY) {
        const float x1 = f.right + .1f, x0 = x1 - 123.7f, y0 = y - 15.15f, y1 = y + 15.15f;
        const bool over = hot(x0, y - touch, x1 - x0, 2 * touch);
        if (listening == id)
            capture(s);
        else if (click(x0, y - touch, x1 - x0, 2 * touch))
            listening = id;
        chase(s.hover, over || listening == id ? 1.f : 0.f, motion::hoverRim);
        chase(s.wait, listening == id ? 1.f : 0.f, motion::keyRim);
        sprite(glass::key, x0 - 952.8f, y - 204.95f);
        rim(x0, y0, x1, y1, 7.1f, s.hover * .13f + s.wait * .25f, rimTone());
        const std::string_view shown = listening == id ? std::string_view("Press key...") : s.key;
        text(field, std::round((x0 + x1 - width(field, shown)) * .5f), std::round(rowY + 5.5f) - 1, shown);
    }
    void capture(State& s) {
        for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_NamedKey_END; ++k) {
            if (k == ImGuiKey_MouseLeft || k == ImGuiKey_MouseWheelX || k == ImGuiKey_MouseWheelY || (k >= ImGuiKey_ReservedForModCtrl && k <= ImGuiKey_ReservedForModSuper))
                continue;
            if (!ImGui::IsKeyPressed(ImGuiKey(k), false))
                continue;
            s.key = k == ImGuiKey_Escape ? "None" : k == ImGuiKey_MouseRight ? "Mouse 2" : k == ImGuiKey_MouseMiddle ? "Mouse 3"
                : k == ImGuiKey_MouseX1 ? "Mouse 4" : k == ImGuiKey_MouseX2 ? "Mouse 5" : ImGui::GetKeyName(ImGuiKey(k));
            ++actions;
            listening = -1;
            return;
        }
    }
    void swatchButton(int id, State& s, const layout::Frame& f, bool own, float y) {
        const float x1 = f.right + .1f, x0 = x1 - f.button, half = own ? 14.2f : 15.35f;
        if (click(x0, y - half, x1 - x0, 2 * half))
            pick(id, (x0 + x1) * .5f, y - half, y + half);
        chase(s.hover, hot(x0, y - half, x1 - x0, 2 * half) ? 1.f : 0.f, motion::hoverRim);
        if (own)
            sprite(glass::colour, x1 - 1076.6f, y - 315.4f);
        else
            sprite(glass::colour_wide, x1 - 619.6f, y - 580.5f);
        rim(x0, y - half, x1, y + half, 7.4f, s.hover * .15f, rimTone());
        if (own)
            disc((x0 + x1) * .5f, y, 11.1f, gray(0, .5f));
        disc((x0 + x1) * .5f, y, own ? 8.8f : 9.8f, s.tint.rgb());
    }

  public:
    // ---- things that open
    void unfold(int id, float x0, float x1, float y0, float y1, const char* options) {
        list.rows = split(options);
        if (list.owner != id)
            list.p = 0; // the same list turns back where it is
        list.owner = id;
        list.open = true;
        list.x = x0 - 4.5f;
        list.w = x1 - x0 + 8.8f;
        const float full = list.rows.size() * 30 + 9.4f;
        list.up = y1 + 2.7f + full > H - 16;
        list.y = list.up ? y0 - 2.7f : y1 + 2.7f;
    }
    void choose(int row) {
        state(list.owner).index = row;
        list.open = false;
        ++actions;
    }
    void pick(int id, float x, float y0, float y1) {
        if (picker.owner != id)
            picker.p = 0;
        picker.owner = id;
        picker.open = true;
        picker.edit = picker.drag = 0;
        picker.x = std::clamp(x - 120.9f, 22.f, W - 26.f - 241.8f);
        picker.arrow = x;
        picker.below = y1 + 9 + 261.6f < H - 14;
        picker.y = id == 0 ? 62.2f : picker.below ? y1 + 9 : y0 - 9 - 261.6f;
    }
    Colour& picked() { return picker.owner == 0 ? accent : state(picker.owner).tint; }
    bool busy() const { return list.open || picker.open; }
    void dismiss() {
        list.open = picker.open = false;
        picker.edit = picker.drag = 0;
        listening = held = -1;
    }
    // The pointer is on something that is just closing: what lies below does not react yet.
    bool covered() const {
        const float full = list.rows.size() * 30 + 9.4f, top = list.up ? list.y - full : list.y;
        return (list.owner >= 0 && !list.open && mouse.x >= list.x && mouse.x < list.x + list.w && mouse.y >= top && mouse.y < top + full) ||
               (picker.owner >= 0 && !picker.open && mouse.x >= picker.x && mouse.x < picker.x + 241.8f && mouse.y >= picker.y && mouse.y < picker.y + 261.6f);
    }

    // press: a click that belongs to what was already open, not the one that has just opened it
    void popups(bool press) {
        drop(press);
        panel(press);
    }

  private:
    void drop(bool press) {
        if (list.owner < 0)
            return;
        list.p = sat(list.p + dt * (list.open ? 1 / motion::listOpen : -1 / motion::listClose));
        if (!list.open && list.p <= 0) {
            list.owner = -1;
            return;
        }
        const float shown = list.shown(), full = list.rows.size() * 30 + 9.4f, h = full * shown, keep = inkFade;
        const float x0 = list.x, x1 = x0 + list.w, y0 = list.up ? list.y - h : list.y, y1 = y0 + h;
        if (h < 1)
            return;
        inkFade *= shown;
        const C core[4] = {gray(48), gray(29), gray(28), gray(33)};
        casing(x0, y0, x1, y1, 8.7f, 1, core[0], core[1], core[2], core[3]);
        dl->PushClipRect({x0 + 4.4f, y0 + 4.4f}, {x1 - 4.4f, y1 - 4.4f}, true);
        const int current = state(list.owner).index;
        int hovered = -1;
        for (int n = 0; n < int(list.rows.size()); ++n) {
            const float a = x0 + 4.9f, b = x1 - 4.9f, top = y0 + 4.9f + 30 * n;
            const bool over = list.open && mouse.x >= a && mouse.x < b && mouse.y >= top + (n ? 3 : 0) && mouse.y < std::min(top + 33, y1);
            if (over)
                hovered = n;
            if (n == current) {
                const C c = accentColour();
                const float bottom = top + 30.6f;
                if (list.open && shown < 1) { // several layers cover the control below at once
                    inkFade = keep * (1 - std::pow(1 - shown, motion::stackRow - 1));
                    auto at = [&](float px, float py) { return across(core[0], core[1], core[2], core[3], (px - x0) / list.w, (py - y0) / h); };
                    slab(a, top, b, bottom, at(a, top), at(b, top), at(b, bottom), at(a, bottom));
                    inkFade = keep * shown;
                }
                const V shape[6] = {{a, top}, {b, top}, {b, bottom - 5}, {b - 5, bottom}, {a + 5, bottom}, {a, bottom - 5}};
                shade(shape, 6, [&](V p) { return fade(c, lerp(.245f, .113f, (p.x - a) / (b - a))); });
                const V edge[4] = {{a, bottom - 5}, {a + 5, bottom - .7f}, {b - 5, bottom - .7f}, {b, bottom - 5}};
                dl->AddPolyline(edge, 4, fade(fade(mix(c, white, .3f), .16f), inkFade), 0, 1.4f);
                box(a + 3.6f, top + 5.9f, a + 6.1f, top + 24.7f, mix(c, white, .5f));
                icon(ink::check, x1 - 21.5f, top + 15.2f, mix(c, gray(245), .88f), 0);
            }
            if (over)
                box(a, top, b, top + 29, fade(white, n == current ? .047f : .08f));
            if (n + 1 < int(list.rows.size()))
                box(a, top + 29.7f, b, top + 31.1f, fade(white, .1f));
            text(label, std::round(x0 + 21.7f), std::round(top + 20.8f), list.rows[n], white, false);
        }
        dl->PopClipRect();
        inkFade = keep;
        if (list.open && press) {
            if (hovered >= 0)
                choose(hovered);
            else
                list.open = false;
        }
    }
    void panel(bool press) {
        if (picker.owner < 0)
            return;
        picker.p = sat(picker.p + dt * (picker.open ? 1 / motion::pickerOpen : -1 / motion::pickerClose));
        if (!picker.open && picker.p <= 0) {
            picker.owner = -1;
            return;
        }
        auto& value = picked();
        const float x = picker.x, y = picker.y, keep = inkFade, w = 241.8f, h = 261.6f;
        press = press && picker.open;
        auto inside = [&](float a, float b, float c, float d) { return mouse.x >= x + a && mouse.x < x + a + c && mouse.y >= y + b && mouse.y < y + b + d; };
        constexpr float squareX = 15.7f, squareY = 14.9f, side = 169.7f, hueX = 197.1f, hueW = 27.2f;
        if (!ImGui::IsMouseDown(0) || !picker.open)
            picker.drag = 0;
        if (press) {
            if (!inside(0, 0, w, h)) {
                commit(value);
                picker.open = false;
            } else {
                const int field = inside(102.8f, 194.9f, 122, 26.5f) ? 1 : inside(32.4f, 229.6f, 48.1f, 21.3f) ? 2 : inside(103.1f, 229.6f, 48.1f, 21.3f) ? 3 : inside(173.6f, 229.6f, 48.1f, 21.3f) ? 4 : 0;
                if (field != picker.edit)
                    commit(value);
                if (field)
                    edit(value, field);
                picker.drag = inside(squareX, squareY, side, side) ? 1 : inside(hueX, squareY, hueW, side) ? 2 : 0;
                actions += field || picker.drag;
            }
        }
        if (picker.drag == 1) {
            value.s = sat((mouse.x - x - squareX) / side);
            value.v = 1 - sat((mouse.y - y - squareY) / side);
        } else if (picker.drag == 2) {
            const float t = sat((mouse.y - y - squareY) / side);
            value.h = .94f + t - std::floor(.94f + t);
        }
        if (picker.edit && picker.open)
            type(value);
        inkFade *= picker.shown();
        // pointer to the button
        const float tip = picker.below ? y - 6.9f : y + h + 6.9f, foot = picker.below ? y + 1.2f : y + h - 1.2f;
        casing(x, y, x + w, y + h, 9.7f, 1, gray(49), gray(48), colour(26, 27, 30), colour(26, 27, 30));
        const V arrow[3] = {{picker.arrow - 7.1f, foot}, {picker.arrow, tip}, {picker.arrow + 7.1f, foot}};
        fill(arrow, 3, gray(44));
        dl->AddPolyline(arrow, 3, fade(gray(168), inkFade), 0, 1.6f);
        // saturation and value
        const C pure = Colour{value.h, 1, 1}.rgb(), now = value.rgb();
        const float sx = x + squareX, sy = y + squareY;
        constexpr int cells = 12; // one layer with the finished colours, so that it fades as one picture
        auto shadeAt = [&](int i, int k) { return mix(mix(white, pure, float(i) / cells), black, float(k) / cells); };
        for (int k = 0; k < cells; ++k)
            for (int i = 0; i < cells; ++i)
                slab(sx + side * i / cells, sy + side * k / cells, sx + side * (i + 1) / cells, sy + side * (k + 1) / cells, shadeAt(i, k), shadeAt(i + 1, k), shadeAt(i + 1, k + 1), shadeAt(i, k + 1));
        const float rx = std::clamp(sx + value.s * side, sx + 6.8f, sx + side - 6.8f), ry = std::clamp(sy + (1 - value.v) * side, sy + 6.8f, sy + side - 6.8f);
        circle(rx, ry, 7.2f, fade(black, .3f), 1.2f);
        circle(rx, ry, 6.f, white, 2.1f);
        // hue
        const float hx = x + hueX;
        for (int i = 0; i < 36; ++i) {
            auto tone = [](float t) { const float hue = .94f + t; return Colour{hue - std::floor(hue), 1, 1}.rgb(); };
            const C a = tone(i / 36.f), b = tone((i + 1) / 36.f);
            slab(hx, sy + side * i / 36, hx + hueW, sy + side * (i + 1) / 36, a, a, b, b);
        }
        float t = value.h - .94f;
        t -= std::floor(t);
        const float my = std::clamp(sy + t * side, sy + 3.1f, sy + side - 3.1f);
        dl->AddRect({hx - 2.6f, my - 3.1f}, {hx + hueW + 2.4f, my + 3.1f}, fade(white, inkFade), 2.2f, 0, 1.9f);
        // current colour and hex value
        casing(x + 14.9f, y + 194.9f, x + 55.5f, y + 221.4f, 5, 1.02f, now, now, now, now, true);
        const Cut face(x + 19.f, y + 199.f, x + 51.4f, y + 217.3f, 2.4f); // the colour reaches up to the bright edge
        band(Cut(x + 17.5f, y + 197.5f, x + 52.9f, y + 218.8f, 3.4f), face, [&](V, float t) { return t < .5f ? now & 0xffffff : now; }, 60);
        shade(face.p, 8, [&](V) { return now; });
        char hex[8];
        std::snprintf(hex, sizeof hex, "%02X%02X%02X", now & 255, now >> 8 & 255, now >> 16 & 255);
        text(tiny, std::round(x + 73.7f), std::round(y + 212.8f), "HEX", gray(238), false);
        casing(x + 102.8f, y + 194.9f, x + 224.8f, y + 221.4f, 5.3f, 1.08f, gray(43), gray(43), gray(38), gray(38));
        text(tiny, std::round(x + 110.7f), std::round(y + 212.3f), "#", gray(236), false);
        entry(1, x + 133.7f, y + 211.8f, hex, colour(165, 166, 176), 0);
        static constexpr struct { const char* name; float pen, box; } channels[] = {{"R", 17.7f, 32.4f}, {"G", 87.7f, 103.1f}, {"B", 158.7f, 173.6f}};
        for (int n = 0; n < 3; ++n) {
            const auto& c = channels[n];
            text(tiny, std::round(x + c.pen), std::round(y + 244.7f), c.name, gray(237), false);
            dl->AddRectFilled({x + c.box, y + 229.6f}, {x + c.box + 48.1f, y + 250.9f}, fade(fade(white, .055f), inkFade), 3.5f);
            entry(2 + n, x + c.box + 23.2f, y + 244.7f, number(float(now >> 8 * n & 255)), gray(228), .5f);
        }
        inkFade = keep;
    }
    void entry(int field, float x, float baseline, std::string_view value, C c, float align) {
        const bool active = picker.edit == field;
        const std::string_view shown = active ? std::string_view(picker.typed) : value;
        const float w = width(tiny, shown), pen = std::round(x - w * align);
        if (active && picker.fresh)
            box(pen - 1.5f, baseline - 12.5f, pen + w + 1.5f, baseline + 3.f, fade(accentColour(), .35f));
        text(tiny, pen, std::round(baseline), shown, active ? white : c, false);
        if (active && !picker.fresh && std::fmod(ImGui::GetTime(), 1.06) < .53)
            box(pen + w + .5f, baseline - 11.5f, pen + w + 1.9f, baseline + 2.f, white);
    }
    void edit(const Colour& value, int field) {
        const C now = value.rgb();
        char text[8];
        if (field == 1)
            std::snprintf(text, sizeof text, "%02X%02X%02X", now & 255, now >> 8 & 255, now >> 16 & 255);
        else
            std::snprintf(text, sizeof text, "%d", now >> 8 * (field - 2) & 255);
        picker.edit = field;
        picker.typed = text;
        picker.fresh = true;
    }
    void apply(Colour& value) const {
        if (picker.typed.empty())
            return;
        const unsigned long typed = std::strtoul(picker.typed.c_str(), nullptr, picker.edit == 1 ? 16 : 10);
        if (picker.edit == 1 && picker.typed.size() == 6)
            value.set(studio::rgb(unsigned(typed)));
        if (picker.edit > 1) {
            const int shift = 8 * (picker.edit - 2);
            value.set((value.rgb() & ~(255u << shift)) | C(std::min(typed, 255ul)) << shift);
        }
    }
    void commit(Colour& value) {
        if (picker.edit)
            apply(value);
        picker.edit = 0;
    }
    void type(Colour& value) {
        const std::size_t limit = picker.edit == 1 ? 6 : 3;
        const auto before = picker.typed;
        for (const ImWchar code : ImGui::GetIO().InputQueueCharacters) {
            const bool digit = code >= '0' && code <= '9', letter = (code >= 'a' && code <= 'f') || (code >= 'A' && code <= 'F');
            if (!digit && !(picker.edit == 1 && letter))
                continue;
            if (picker.fresh)
                picker.typed.clear();
            picker.fresh = false;
            if (picker.typed.size() < limit)
                picker.typed += char(code >= 'a' ? code - 32 : code);
        }
        if (ImGui::IsKeyPressed(ImGuiKey_Backspace)) {
            if (picker.fresh)
                picker.typed.clear();
            else if (!picker.typed.empty())
                picker.typed.pop_back();
            picker.fresh = false;
        }
        if (picker.typed != before)
            apply(value);
        if (ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false))
            commit(value);
    }
};
} // namespace studio
