#pragma once
// Drawing in menu pixels. Screen::draw places and scales the finished vertices.
#include "../config/layout.hpp"
#include "../resources/crystal/sprites.hpp"
#include "kit.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <string_view>

namespace studio {
using V = ImVec2;
using C = ImU32;
struct V3 { float x, y, z; };
constexpr C rgb(unsigned hex) { return IM_COL32(hex >> 16, (hex >> 8) & 255, hex & 255, 255); }
inline constexpr C white = 0xffffffff, black = 0xff000000;
inline float sat(float x) { return std::clamp(x, 0.f, 1.f); }
inline float stacked(float x, float layers) { return 1 - std::pow(1 - sat(x), layers); }
inline float lerp(float a, float b, float t) { return a + (b - a) * t; }
inline C fade(C c, float a) { return (c & 0xffffff) | (C((c >> 24) * sat(a) + .5f) << 24); }
inline C mix(C a, C b, float t) {
    t = sat(t);
    auto channel = [&](int shift) { return C(((a >> shift) & 255) * (1 - t) + ((b >> shift) & 255) * t + .5f) << shift; };
    return channel(0) | channel(8) | channel(16) | channel(24);
}
inline C gray(float level, float alpha = 1) {
    const int v = int(std::clamp(level, 0.f, 255.f) + .5f);
    return IM_COL32(v, v, v, int(sat(alpha) * 255 + .5f));
}
inline C colour(float r, float g, float b, float alpha = 1) {
    auto byte = [](float v) { return int(std::clamp(v, 0.f, 255.f) + .5f); };
    return IM_COL32(byte(r), byte(g), byte(b), int(sat(alpha) * 255 + .5f));
}

// Moves and turns a group, used by the wheel.
struct Pose {
    V at{};
    float c = 1, s = 0;
    static Pose turned(V at, float angle) { return {at, std::cos(angle), std::sin(angle)}; }
    V operator()(float x, float y) const { return {at.x + x * c - y * s, at.y + x * s + y * c}; }
};

// Rectangle with cut corners, clockwise from the upper left.
struct Cut {
    V p[8];
    Cut(float x0, float y0, float x1, float y1, float c)
        : p{{x0, y0 + c}, {x0 + c, y0}, {x1 - c, y0}, {x1, y0 + c}, {x1, y1 - c}, {x1 - c, y1}, {x0 + c, y1}, {x0, y1 - c}} {}
};

struct Surface {
    Kit* kit;
    ImDrawList* dl = nullptr;
    V mouse{-1e5f, -1e5f};      // in menu pixels
    float unit = 1;             // screen pixels per menu pixel
    float dt = 0;
    float glassFade = 1, inkFade = 1;
    bool allow = true;          // false while a popup takes the input
    bool engaged = false;       // a slider holds the pointer: nothing else reacts
    bool taken = false;         // one press works one control
    int actions = 0;
    explicit Surface(Kit& resources) : kit(&resources) {}

    // ---- input
    bool hot(float x, float y, float w, float h) const { return allow && !engaged && mouse.x >= x && mouse.x < x + w && mouse.y >= y && mouse.y < y + h; }
    bool click(float x, float y, float w, float h) {
        if (taken || !hot(x, y, w, h) || !ImGui::IsMouseClicked(0))
            return false;
        taken = true;
        ++actions;
        return true;
    }
    float chase(float& value, float goal, float rate) const {
        value += (goal - value) * (1 - std::exp(-rate * dt));
        if (std::fabs(goal - value) < .0002f)
            value = goal;
        return value;
    }

    // ---- plain shapes
    void box(float x0, float y0, float x1, float y1, C c) { if (c >> 24) dl->AddRectFilled({x0, y0}, {x1, y1}, fade(c, inkFade)); }
    void fill(const V* points, int count, C c) { if (c >> 24) dl->AddConvexPolyFilled(points, count, fade(c, inkFade)); }
    void disc(float x, float y, float r, C c) { dl->AddCircleFilled({x, y}, r, fade(c, inkFade), 48); }
    void circle(float x, float y, float r, C c, float width) { dl->AddCircle({x, y}, r, fade(c, inkFade), 48, width); }
    // Colour depends on the position. Without soft edges, for areas whose border lies below something else.
    template <class F> void shade(const V* points, int count, F tone) {
        const V uv = ImGui::GetFontTexUvWhitePixel();
        dl->PrimReserve((count - 2) * 3, count);
        const auto base = dl->_VtxCurrentIdx;
        for (int i = 0; i < count; ++i)
            dl->PrimWriteVtx(points[i], uv, fade(tone(points[i]), inkFade));
        for (int i = 2; i < count; ++i) {
            dl->PrimWriteIdx(ImDrawIdx(base));
            dl->PrimWriteIdx(ImDrawIdx(base + i - 1));
            dl->PrimWriteIdx(ImDrawIdx(base + i));
        }
    }
    void slab(float x0, float y0, float x1, float y1, C leftTop, C rightTop, C rightBottom, C leftBottom) {
        dl->AddRectFilledMultiColor({x0, y0}, {x1, y1}, fade(leftTop, inkFade), fade(rightTop, inkFade), fade(rightBottom, inkFade), fade(leftBottom, inkFade));
    }
    // Soft streak from a to b: full strength in the middle, nothing at half the width to both sides
    void ramp(V a, V b, float half, C c) {
        const V uv = ImGui::GetFontTexUvWhitePixel();
        const C full = fade(c, inkFade), none = full & 0xffffff;
        dl->PrimReserve(12, 6);
        const auto base = dl->_VtxCurrentIdx;
        for (const V& p : {a, b})
            for (int n = -1; n <= 1; ++n)
                dl->PrimWriteVtx({p.x + n * half, p.y}, uv, n ? none : full);
        for (int i : {0, 1})
            for (int n : {0, 1, 4, 0, 4, 3})
                dl->PrimWriteIdx(ImDrawIdx(base + i + n));
    }
    // Ring between two outlines. tone(position, 0 outside ... 1 inside)
    template <class F> void band(const Cut& outer, const Cut& inner, F tone, float piece = 14) {
        const V uv = ImGui::GetFontTexUvWhitePixel();
        for (int i = 0; i < 8; ++i) {
            const V a = outer.p[i], b = outer.p[(i + 1) & 7], c = inner.p[(i + 1) & 7], d = inner.p[i];
            const int parts = std::max(1, int(std::hypot(b.x - a.x, b.y - a.y) / piece));
            dl->PrimReserve(parts * 6, parts * 2 + 2);
            const auto base = dl->_VtxCurrentIdx;
            for (int k = 0; k <= parts; ++k) {
                const float t = float(k) / parts;
                const V u{lerp(a.x, b.x, t), lerp(a.y, b.y, t)}, v{lerp(d.x, c.x, t), lerp(d.y, c.y, t)};
                dl->PrimWriteVtx(u, uv, fade(tone(u, 0.f), inkFade));
                dl->PrimWriteVtx(v, uv, fade(tone(v, 1.f), inkFade));
            }
            for (int k = 0; k < parts; ++k)
                for (int n : {0, 2, 3, 0, 3, 1})
                    dl->PrimWriteIdx(ImDrawIdx(base + 2 * k + n));
        }
    }

    // ---- text: the fonts carry the letter shapes and widths of the original size, sharp at every scale
    static const char* next(const char* at, const char* end, unsigned& code) {
        const auto first = static_cast<unsigned char>(*at++);
        const int more = first < 0x80 ? 0 : first < 0xe0 ? 1 : first < 0xf0 ? 2 : 3;
        code = more ? first & (0x3f >> more) : first;
        for (int i = 0; i < more && at < end; ++i)
            code = code << 6 | (static_cast<unsigned char>(*at++) & 0x3f);
        return at;
    }
    float width(Face face, std::string_view s) const {
        float sum = 0;
        unsigned code = 0;
        for (const char* at = s.data(), * end = at + s.size(); at < end;) {
            at = next(at, end, code);
            sum += kit->font[face]->FindGlyph(ImWchar(code))->AdvanceX;
        }
        return sum / kit->density;
    }
    // Pen and baseline in menu pixels, inside the pose if there is one.
    void text(Face face, float x, float baseline, std::string_view s, C c = white, bool halo = true, const Pose* pose = nullptr) {
        struct Look { float reach, strength; };
        static constexpr Look looks[faces] = {{1.35f, .375f}, {1.45f, .325f}, {1.45f, .286f}, {0, 0}, {1.35f, .375f}};
        const Look& look = looks[face];
        auto* font = kit->font[face];
        const float scale = 1 / kit->density;
        const Pose own = pose ? *pose : Pose{};
        const int copies = halo && look.reach > 0 ? 9 : 1;
        for (int copy = 9 - copies; copy < 9; ++copy) {
            static constexpr signed char way[9][2] = {{-1, -1}, {0, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}, {0, 0}};
            const float ox = way[copy][0] * look.reach, oy = way[copy][1] * look.reach;
            const C ink = fade(copy < 8 ? fade(black, look.strength * float(c >> 24) / 255) : c, inkFade);
            float pen = x;
            unsigned code = 0;
            for (const char* at = s.data(), * end = at + s.size(); at < end;) {
                at = next(at, end, code);
                const auto* glyph = font->FindGlyph(ImWchar(code));
                if (glyph->Visible) {
                    const float x0 = pen + ox + glyph->X0 * scale, x1 = pen + ox + glyph->X1 * scale;
                    const float y0 = baseline + oy + (glyph->Y0 - font->Ascent) * scale, y1 = baseline + oy + (glyph->Y1 - font->Ascent) * scale;
                    dl->PrimReserve(6, 4);
                    dl->PrimQuadUV(own(x0, y0), own(x1, y0), own(x1, y1), own(x0, y1), {glyph->U0, glyph->V0}, {glyph->U1, glyph->V0}, {glyph->U1, glyph->V1}, {glyph->U0, glyph->V1}, ink);
                }
                pen += glyph->AdvanceX * scale;
            }
        }
    }
    void icon(ink::Name name, float x, float y, C c = white, float halo = .185f, const Pose* pose = nullptr) {
        const auto& m = kit->ink.mask[name];
        const Pose own = pose ? *pose : Pose{};
        if (!pose) {
            const V at = ink::Set::place(name, x, y);
            x = at.x;
            y = at.y;
        }
        for (int copy = halo > 0 ? 0 : 8; copy < 9; ++copy) {
            static constexpr signed char way[9][2] = {{-1, -1}, {0, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}, {0, 0}};
            const float reach = way[copy][0] && way[copy][1] ? 1.56f : 2.2f, px = x + way[copy][0] * reach, py = y + way[copy][1] * reach;
            const float x0 = px + m.x, x1 = x0 + m.w, y0 = py + m.y, y1 = y0 + m.h;
            dl->PrimReserve(6, 4);
            dl->PrimQuadUV(own(x0, y0), own(x1, y0), own(x1, y1), own(x0, y1), m.from, {m.to.x, m.from.y}, m.to, {m.from.x, m.to.y}, fade(copy < 8 ? fade(black, halo * float(c >> 24) / 255) : c, inkFade));
        }
    }

    // ---- glass sprites; a and b are corners inside the sprite, in its own pixels
    void glass(const V (&corner)[4], const V (&at)[4], C c) {
        dl->PushTextureID(kit->glass);
        dl->PrimReserve(6, 4);
        dl->PrimQuadUV(corner[0], corner[1], corner[2], corner[3], at[0], at[1], at[2], at[3], fade(c, glassFade));
        dl->PopTextureID();
    }
    void piece(const glass::Sprite& s, float u0, float v0, float u1, float v1, float x0, float y0, float x1, float y1, float alpha = 1, C c = white) {
        if (x1 <= x0 || y1 <= y0 || alpha <= 0)
            return;
        const float a = (s.u + u0) / glass::atlasW, b = (s.u + u1) / glass::atlasW, d = (s.v + v0) / glass::atlasH, e = (s.v + v1) / glass::atlasH;
        glass({{x0, y0}, {x1, y0}, {x1, y1}, {x0, y1}}, {{a, d}, {b, d}, {b, e}, {a, e}}, fade(c, alpha));
    }
    void sprite(const glass::Sprite& s, float dx = 0, float dy = 0, float alpha = 1) { piece(s, 0, 0, s.w, s.h, s.x + dx, s.y + dy, s.x + dx + s.w, s.y + dy + s.h, alpha); }
    // Keeps both ends and stretches the part between them.
    void stretchX(const glass::Sprite& s, float keepLeft, float keepRight, float x0, float x1, float y, float alpha = 1) {
        const float left = std::min(keepLeft, (x1 - x0) * keepLeft / (keepLeft + keepRight)), right = std::min(keepRight, x1 - x0 - left);
        piece(s, 0, 0, left, s.h, x0, y, x0 + left, y + s.h, alpha);
        piece(s, keepLeft, 0, s.w - keepRight, s.h, x0 + left, y, x1 - right, y + s.h, alpha);
        piece(s, s.w - right, 0, s.w, s.h, x1 - right, y, x1, y + s.h, alpha);
    }
};
inline std::string number(float value, const char* unit = "") {
    char text[32];
    std::snprintf(text, sizeof text, "%d%s", int(std::lround(value)), unit);
    return text;
}
} // namespace studio
