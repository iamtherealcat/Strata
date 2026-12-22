#pragma once
// Window body, crystal frame and the panes with their title plates.
#include "draw.hpp"

namespace studio {
struct Panes : Surface {
    using Surface::Surface;
    float day = 1; // 1 = light ... 0 = dark
    C glow = white; // accent as light on dark glass

    // Colour of the running theme: colour and opacity change evenly, each on its own.
    C mixed(C night, C light) const {
        const float a = lerp(night >> 24, light >> 24, day);
        const C c = mix(night | 0xff000000, light | 0xff000000, day);
        return (c & 0xffffff) | C(a + .5f) << 24;
    }
    // Overlay that turns the picture B below into gain * B + offset, at night and in the light. The original mixes
    // in linear light: what lies behind darkens late and returns early.
    C overlay(float gainNight, V3 night, float gainLight, V3 light) const {
        const float a = 1 - lerp(gainNight, gainLight, std::pow(day, .6f));
        return colour(lerp(night.x, light.x, day) / a, lerp(night.y, light.y, day) / a, lerp(night.z, light.z, day) / a, a);
    }
    void body() {
        const Cut shape(3.f, 3.f, W - 3.f, H - 3.f, 14.f);
        if (kit->backdrop) { // blurred picture behind the window
            dl->PushTextureID(kit->backdrop);
            dl->PrimReserve(18, 8);
            const auto base = dl->_VtxCurrentIdx;
            for (const V& p : shape.p)
                dl->PrimWriteVtx(p, {p.x / W, p.y / H}, white);
            for (int i = 2; i < 8; ++i)
                for (int n : {0, i - 1, i})
                    dl->PrimWriteIdx(ImDrawIdx(base + n));
            dl->PopTextureID();
        }
        const C c = overlay(.115f, {3.1f, 5.1f, 6.8f}, .755f, {12, 12, 12});
        shade(shape.p, 8, [&](V) { return c; });
    }
    // Light that the crystals throw onto the body. It travels with the reflections and has the colour of the accent.
    void thrown() {
        const auto& s = glass::thrown;
        piece(s, 0, 0, s.w, s.h, s.x, s.y, s.x + s.w * glass::lightStep, s.y + s.h * glass::lightStep, lerp(1.f, .57f, day), glow);
    }
    void frame() {
        using namespace glass;
        piece(win_top, 2, 0, 1038, 20, 46, -2, 1082, 18);
        piece(win_bottom, 2, 0, 1038, 24, 46, 714, 1082, 738);
        piece(win_left, 0, 2, 24, 646, -2, 46, 22, 690);
        piece(win_right, 0, 2, 24, 646, 1106, 46, 1130, 690);
        for (const auto* s : {&win_tl, &win_tr, &win_bl, &win_br})
            sprite(*s);
    }

  private:
    // Crystal frame of each pane, taken from the place where it was recorded
    struct Parts { const glass::Sprite *top, *tr, *right, *br, *bottom, *bl, *left, *glow, *spark; };
    static const Parts& parts(layout::Place place) {
        using namespace glass;
#define STRATA_PARTS(n) {&n##_top, &n##_tr, &n##_right, &n##_br, &n##_bottom, &n##_bl, &n##_left, &n##_glow, &n##_spark}
        static constexpr Parts table[] = {STRATA_PARTS(pane), STRATA_PARTS(u), STRATA_PARTS(v), STRATA_PARTS(pane), STRATA_PARTS(lt), STRATA_PARTS(lb), STRATA_PARTS(rl), STRATA_PARTS(rt), STRATA_PARTS(rb)};
#undef STRATA_PARTS
        return table[place];
    }

    // Faint light below the brightest facet of the plate, only to be seen in the dark theme
    void bloom(float x, float y) {
        constexpr int steps = 24;
        const C c = fade(fade(glow, .11f * (1 - day)), inkFade);
        if (c >> 24 == 0)
            return;
        const V uv = ImGui::GetFontTexUvWhitePixel();
        dl->PrimReserve(steps * 3, steps + 2);
        const auto base = dl->_VtxCurrentIdx;
        dl->PrimWriteVtx({x, y}, uv, c);
        for (int i = 0; i <= steps; ++i) {
            const float a = 3.1415927f * i / steps;
            dl->PrimWriteVtx({x - 80 * std::cos(a), y + 10 * std::sin(a)}, uv, c & 0xffffff);
        }
        for (int i = 0; i < steps; ++i)
            for (int n : {0, i + 1, i + 2})
                dl->PrimWriteIdx(ImDrawIdx(base + n));
    }

  public:
    void pane(layout::Place place, std::string_view title) {
        const auto& f = layout::frames[place];
        const bool rightSide = f.x0 > 400;
        const float glassText = inkFade;
        inkFade = glassFade;
        // glass sheet, slightly lifted from the body
        const C sheet = rightSide ? overlay(.48f, {4.6f, 5.5f, 6.2f}, .92f, {4.4f, 4.4f, 4.4f}) : overlay(.855f, {1.7f, 2.f, 2.5f}, .98f, {2.6f, 2.6f, 2.6f});
        shade(Cut(f.x0 + 5, f.y0 + 5, f.x1 - 5, f.y1 - 5, 12).p, 8, [&](V) { return sheet; });
        // Strip behind the title: two leaning reflections part it into three kinds of glass
        static constexpr float lean[][2] = {{0, 1}, {-1, 0}, {-.5f, .3f}, {-.5f, -1}, {-.5f, -1}, {-1.5f, -1}, {-3, 2}, {-3, 1.5f}, {-3, 1.5f}}; // measured per pane
        const float top = f.y0 + 8, line = f.line, start = f.x0 + 9, end = f.x1 - 8, plateEnd = f.x0 - .2f + f.plate;
        auto first = [&](float y) { return plateEnd - 6.3f + lean[place][0] - 2.3f * (y - f.y0 - 18.5f); };
        auto second = [&](float y) { return f.x1 - 95.6f + lean[place][1] - 2.1f * (y - f.y0 - 22.6f); };
        const V left[4] = {{start, top}, {first(top), top}, {first(line), line}, {start, line}}, right[4] = {{second(top), top}, {end, top}, {end, line}, {second(line), line}};
        const V middle[4] = {left[1], right[0], right[3], left[2]};
        const C veil = colour(79, 83, 86, .33f), dim = gray(0, .11f);
        fill(left, 4, mixed(dim, veil));
        fill(middle, 4, mixed(gray(255, .033f), veil));
        fill(right, 4, mixed(dim, gray(61, .3f)));
        ramp({first(top), top}, {first(line), line}, 6, mixed(gray(67, .46f), gray(143, .125f)));
        ramp({second(top), top}, {second(line), line}, 6, mixed(gray(79, .73f), gray(161, .23f)));
        const float x = plateEnd - 40, width = f.line == std::floor(f.line) ? 1.f : 1.4f, middleY = f.line + .5f;
        const V rule[4] = {{x, middleY - width / 2}, {f.x1 - 9.4f, middleY - width / 2}, {f.x1 - 9.4f, middleY + width / 2}, {x, middleY + width / 2}};
        fill(rule, 4, gray(255, lerp(.25f, .45f, day)));
        inkFade = glassText;
        // crystal
        const auto& p = parts(place);
        for (const auto* light : {p.glow, p.spark}) // coloured light thrown into the pane
            piece(*light, 0, 0, light->w, light->h, light->x, light->y, light->x + light->w * glass::lightStep, light->y + light->h * glass::lightStep);
        const float cornerX = f.x1 - 33.7f, bottomY = f.y1 - 34.9f;
        auto part = [&](const glass::Sprite& s, float x0, float y0, float x1, float y1) { piece(s, x0 - s.x, y0 - s.y, x1 - s.x, y1 - s.y, x0, y0, x1, y1); };
        // The bar goes on below the slanted end of the plate: mirror its first pixels there.
        const float seam = std::max(plateEnd - 1, p.top->x + .5f), under = seam - plateEnd + 14, below = f.y0 + 1.6f - p.top->y;
        piece(*p.top, seam + under - p.top->x, below, seam - p.top->x, p.top->h, seam - under, p.top->y + below, seam, p.top->y + p.top->h);
        piece(*p.top, 2 * seam - plateEnd + 1 - p.top->x, 0, seam - p.top->x, below, plateEnd - 1, p.top->y, seam, p.top->y + below);
        part(*p.top, seam, p.top->y, cornerX, p.top->y + p.top->h);
        part(*p.bottom, f.x0 + 35.2f, p.bottom->y, cornerX, p.bottom->y + p.bottom->h);
        part(*p.left, p.left->x, f.y0 + 31, p.left->x + p.left->w, bottomY);
        part(*p.right, p.right->x, f.y0 + 35.2f, p.right->x + p.right->w, bottomY);
        part(*p.tr, cornerX, p.tr->y, p.tr->x + p.tr->w, f.y0 + 35.2f);
        part(*p.br, cornerX, bottomY, p.br->x + p.br->w, p.br->y + p.br->h);
        part(*p.bl, p.bl->x, bottomY, f.x0 + 35.2f, p.bl->y + p.bl->h);
        bloom(plateEnd - 66, line + 1);
        const float plateX = f.x0 - 5, plateY = f.y0 - 14.8f + f.plateY, plateEndY = plateY + glass::plate.h * f.plateScale;
        if (rightSide) { // the tip lies over another part of the picture and shows it
            const float cut = plateEnd - 100;
            const auto& tip = f.plateScale < 1 ? glass::plate_end2 : glass::plate_end;
            piece(glass::plate, 0, 0, 60, glass::plate.h, plateX, plateY, plateX + 60, plateEndY);
            piece(glass::plate, 60, 0, 149.4f, glass::plate.h, plateX + 60, plateY, cut, plateEndY);
            piece(tip, 887.6f - 100 - tip.x, 0, tip.w, tip.h, cut, plateY, plateEnd + tip.x + tip.w - 887.6f, plateY + tip.h * f.plateScale);
        } else
            stretchX(glass::plate, 60, 92, plateX, plateX + 257 + f.plate - 245.6f, plateY);
        text(heading, f.title, f.titleY, title);
    }
};
} // namespace studio
