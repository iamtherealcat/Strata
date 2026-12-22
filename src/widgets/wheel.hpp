#pragma once
// Turning wheel on the left: eight entries, five of them visible.
#include "../config/motion.hpp"
#include "panes.hpp"
#include <array>

namespace studio {
struct Wheel : Panes {
    using Panes::Panes;
    struct Entry { const char* name; ink::Name icon; int slot; float x, y; bool leaning; };
    // Place of the icon at rest, in pixels of the reduced recording.
    static constexpr Entry entries[8] = {
        {"Combat", ink::crosshairWheel, 0, 35.05f, 139.05f, false}, {"Visuals", ink::eye, 1, 71.58f, 212.8f, false},
        {"Movement", ink::runner, 2, 83.5f, 287.65f, false},        {"Misc", ink::slidersWheel, 3, 70.2f, 367.95f, false},
        {"Configs", ink::cards, 4, 33.1f, 443.3f, false},           {"HUD", ink::eye, 2, 82.3f, 288.6f, true},
        {"Bindings", ink::pointerWheel, 3, 68.3f, 371.65f, true},   {"Style", ink::slidersWheel, 4, 26.5f, 442.9f, true}};
    float turn = 0, turnGoal = 0;
    float notch = 0;                // part of a notch, for wheels and pads that send fractions
    std::array<float, 8> lit{1};

    static float angle(float slot) { return layout::wheelFirst + layout::wheelStep * slot; }
    static float tilt(float turn) { return std::max(layout::wheelTilt * turn, layout::wheelTiltMax); }

    void rings() {
        for (const auto* s : {&glass::ring_outer, &glass::ring_inner}) {
            const float first = s->x, span = s == &glass::ring_outer ? 2.05f : 1.4f;
            const int parts = 64;
            dl->PushTextureID(kit->glass);
            dl->PrimReserve(parts * 6, parts * 2 + 2);
            const auto base = dl->_VtxCurrentIdx;
            for (int i = 0; i <= parts; ++i) {
                const float t = float(i) / parts, a = first + span * t, c = std::cos(a), d = std::sin(a), u = (s->u + s->w * t) / glass::atlasW;
                dl->PrimWriteVtx({layout::wheelX + s->y * c, layout::wheelY + s->y * d}, {u, s->v / glass::atlasH}, white);
                dl->PrimWriteVtx({layout::wheelX + (s->y + s->h) * c, layout::wheelY + (s->y + s->h) * d}, {u, (s->v + s->h) / glass::atlasH}, white);
            }
            for (int i = 0; i < parts; ++i)
                for (int n : {0, 1, 3, 0, 3, 2})
                    dl->PrimWriteIdx(ImDrawIdx(base + 2 * i + n));
            dl->PopTextureID();
        }
    }
    // Entry below the pointer or -1
    int entryAt(V p) const {
        const float x = p.x - layout::wheelX, y = p.y - layout::wheelY, r = std::hypot(x, y);
        const float slot = (std::atan2(y, x) - layout::wheelFirst) / layout::wheelStep;
        if (!allow || engaged || p.x < 0 || r < 245 || r > 354 || slot < -.5f || slot >= 4.5f)
            return -1;
        const int n = int(std::floor(slot + turn + .5f));
        return n >= 0 && n < 8 ? n : -1;
    }
    bool overWheel() const { return allow && mouse.x >= 0 && std::hypot(mouse.x - layout::wheelX, mouse.y - layout::wheelY) < 365; }
    // Returns the clicked entry or -1.
    int wheel(int active) {
        const auto& io = ImGui::GetIO();
        if (!overWheel() || notch * io.MouseWheel < 0)
            notch = 0;
        if (overWheel() && !io.KeyCtrl) {
            const float whole = std::trunc(notch += io.MouseWheel);
            notch -= whole;
            turnGoal = std::clamp(turnGoal - whole, 0.f, float(layout::wheelLast));
        }
        chase(turn, turnGoal, motion::wheel);
        for (int n = 0; n < 8; ++n) {
            chase(lit[n], n == active ? 1.f : 0.f, motion::control);
            const float slot = n - turn;
            if (slot > -.9f && slot < 5.2f)
                segment(n, slot, stacked(lit[n], motion::stackSegment));
        }
        for (int n = 0; n < 8; ++n)
            if (const float slot = n - turn; slot > -.9f && slot < 5.2f)
                caption(n, slot);
        const int hit = entryAt(mouse);
        if (hit >= 0 && !taken && ImGui::IsMouseClicked(0)) {
            taken = true;
            ++actions;
            return hit;
        }
        return -1;
    }

  private:
    struct Look { const glass::Sprite *off, *on; };
    void segment(int n, float slot, float light) {
        using namespace glass;
        static constexpr Look s[] = {{&s0_off, &s0_on}, {&s1_off, &s1_on}, {&s2_off, &s2_on}, {&s3_off, &s3_on}, {&s4_off, &s4_on}};
        static constexpr Look b0{&b0_off, &b0_on}, b1{&b1_off, &b1_on}, b3{&b3_off, &b3_on}, b4{&b4_off, &b4_on};
        Look from = s[std::min(n, 4)], to = from;
        float t = 0;
        if (n == 3 || n == 4) {              // recorded at both ends of the turn
            to = n == 3 ? b0 : b1;
            t = turn / layout::wheelLast;
        } else if (n > 4) {                  // same shape as Movement, the picture belongs to the slot
            from = slot < 3 ? s[2] : slot < 4 ? b3 : b4;
            to = slot < 3 ? b3 : b4;
            t = slot < 2 ? 0.f : slot >= 4 ? 0.f : slot - std::floor(slot);
            from.on = to.on = s[2].on;       // never recorded lit: keep the light of the same shape
        }
        // At the lower edge of the window the glass lies in shadow.
        const float shadow = n > 4 ? sat((slot - 4.3f) / .25f) * day : 0.f;
        const C tone = studio::colour(lerp(255, 58, shadow), lerp(255, 63, shadow), lerp(255, 70, shadow));
        const float a = angle(slot);
        const Pose pose = Pose::turned({layout::wheelX, layout::wheelY}, a);
        auto put = [&](const Sprite& q, float alpha) {
            if (alpha < .002f) return;
            const float u0 = q.u / atlasW, u1 = (q.u + q.w) / atlasW, v0 = q.v / atlasH, v1 = (q.v + q.h) / atlasH;
            glass({pose(q.x, q.y), pose(q.x + q.w, q.y), pose(q.x + q.w, q.y + q.h), pose(q.x, q.y + q.h)}, {{u0, v0}, {u1, v0}, {u1, v1}, {u0, v1}}, fade(tone, alpha));
        };
        if (light < .999f) {
            put(*from.off, 1);
            put(*to.off, t);
        }
        put(*from.on, light);
        if (to.on != from.on)
            put(*to.on, light * t);
    }
    void caption(int n, float slot) {
        const auto& e = entries[n];
        // The group sits at a fixed place of the segment but only leans a little with the wheel.
        const float lean = e.leaning ? layout::wheelTiltMax : 0.f, rest = angle(float(e.slot)), below = 13.6f;
        const V anchor{(e.x - .5f) / .75f - below * std::sin(lean) - layout::wheelX, (e.y - .25f) / .75f + below * std::cos(lean) - layout::wheelY};
        const float c = std::cos(rest), s = std::sin(rest), r = anchor.x * c + anchor.y * s, t = anchor.y * c - anchor.x * s;
        const V at = Pose::turned({layout::wheelX, layout::wheelY}, angle(slot))(r, t);
        const Face face = width(label, e.name) > 74 ? narrow : label; // long names get the next smaller font
        const float pen = std::floor(at.x + 1.48f - width(face, e.name) * .5f), base = std::round(at.y - below + 31.8f);
        const Pose pose = Pose::turned(at, tilt(turn));
        icon(e.icon, 0, -below, white, .185f, &pose);
        text(face, pen - at.x, base - at.y, e.name, white, true, &pose);
    }
};
} // namespace studio
