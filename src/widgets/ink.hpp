#pragma once
// Turns the measured outlines of the icons and of the wordmark into coverage masks in the font texture.
#include "icons.hpp"
#include "imgui.h"
#include "wordmark.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace studio::ink {
enum Name : int {
    crosshair, pointer, funnel, eye, runner, sliders, cards, moon, sun, check, chevron,
    crosshairWheel, pointerWheel, slidersWheel,
    wordmark, wordmarkGlow, count
};
struct Mask {
    float x = 0, y = 0, w = 0, h = 0; // place relative to the centre of the icon, wordmark: place in the window
    ImVec2 from{}, to{};              // texture coordinates
};

inline float segmentDistance(float px, float py, icons::Point a, icons::Point b, bool cutStart, bool cutEnd, float half) {
    const float dx = b.x - a.x, dy = b.y - a.y, length = std::sqrt(dx * dx + dy * dy);
    if (length < 1e-6f)
        return std::hypot(px - a.x, py - a.y) - half;
    const float along = ((px - a.x) * dx + (py - a.y) * dy) / length, across = std::fabs((px - a.x) * dy - (py - a.y) * dx) / length;
    if (along < 0)
        return cutStart ? std::max(across - half, -along) : std::hypot(along, across) - half;
    if (along > length)
        return cutEnd ? std::max(across - half, along - length) : std::hypot(along - length, across) - half;
    return cutStart || cutEnd ? std::max(across - half, std::max(cutStart ? -along : -1e9f, cutEnd ? along - length : -1e9f)) : across - half;
}
inline float polygonDistance(float px, float py, const float* xy, int points, bool& inside) {
    float best = 1e9f;
    for (int i = 0, j = points - 1; i < points; j = i++) {
        const float ax = xy[2 * j], ay = xy[2 * j + 1], bx = xy[2 * i], by = xy[2 * i + 1];
        const float dx = bx - ax, dy = by - ay, t = std::clamp(((px - ax) * dx + (py - ay) * dy) / (dx * dx + dy * dy), 0.f, 1.f);
        best = std::min(best, std::hypot(px - ax - t * dx, py - ay - t * dy));
        if ((ay > py) != (by > py) && px < (bx - ax) * (py - ay) / (by - ay) + ax)
            inside = !inside;
    }
    return best;
}
inline float coverage(const icons::Icon& icon, float px, float py, float scale, float stroke) {
    float best = 0;
    for (std::size_t n = 0; n < icon.count; ++n) {
        const auto& shape = icon.shapes[n];
        float distance = 1e9f;
        if (shape.filled) {
            bool inside = false;
            distance = polygonDistance(px, py, &shape.points[0].x, int(shape.count), inside);
            distance = inside ? -distance : distance;
        }
        if (!shape.filled || shape.width > 0) {
            const int last = int(shape.count) - (shape.closed ? 0 : 1);
            for (int i = 0; i < last; ++i)
                distance = std::min(distance, segmentDistance(px, py, shape.points[i], shape.points[(i + 1) % shape.count],
                    !shape.closed && !shape.round_caps && i == 0, !shape.closed && !shape.round_caps && i == last - 1, shape.width * stroke * .5f));
        }
        best = std::max(best, std::clamp(.5f - distance * scale, 0.f, 1.f));
    }
    return best;
}

class Set {
    struct Job {
        const icons::Icon* icon;
        float size, stroke;
        float dx = 0, dy = 0; // the icons of the title bar always sit at the same place between two pixels, that keeps them crisp
        bool fixed = false;
    };
    std::array<int, count> rects{};
    float density = 1;
    static const Job& job(int n) {
        static const Job jobs[] = {
            {&icons::crosshair, icons::small_size, icons::crosshair_small_width_scale, .07f, .39f, true}, {&icons::pointer, icons::small_size, .95f, -.34f, .44f, true},
            {&icons::funnel, icons::small_size, .96f, -.4f, .14f, true}, {&icons::eye, icons::wheel_size, 1}, {&icons::runner, icons::wheel_size, 1},
            {&icons::sliders, icons::small_size, 1}, {&icons::cards, icons::wheel_size, 1}, {&icons::moon, icons::small_size, 1, .26f, .45f, true},
            {&icons::sun, icons::small_size, .87f, -.05f, .12f, true}, {&icons::check, icons::small_size, 1}, {&icons::chevron_down, icons::small_size, 1},
            {&icons::crosshair, icons::wheel_size, 1}, {&icons::pointer, icons::wheel_size, icons::pointer_wheel_width_scale},
            {&icons::sliders, icons::wheel_size, 1}};
        return jobs[n];
    }
    static constexpr float video = 4.f / 3.f;   // the outlines were measured in the reduced picture
    static constexpr float glow = 9.f;          // reach of the light around the wordmark

  public:
    std::array<Mask, count> mask{};
    // Moves an icon that has a fixed place between two pixels to the nearest such place. The mask holds the rest.
    static ImVec2 place(int n, float x, float y) {
        if (n >= wordmark || !job(n).fixed)
            return {x, y};
        return {std::round(x - job(n).dx), std::round(y - job(n).dy)};
    }
    // Call before the atlas is built.
    void reserve(ImFontAtlas& atlas, float pixels) {
        density = pixels;
        for (int n = 0; n < wordmark; ++n) {
            const float half = std::ceil(job(n).size * video * .5f + 1.5f);
            mask[n] = {-half, -half, 2 * half, 2 * half};
        }
        mask[wordmark] = {32.f, 24.f, 218.f, 33.f};
        mask[wordmarkGlow] = {32.f - 2 * glow, 24.f - 2 * glow, 218.f + 4 * glow, 33.f + 4 * glow};
        for (int n = 0; n < count; ++n) {
            const float scale = n == wordmarkGlow ? .5f : density;
            rects[n] = atlas.AddCustomRectRegular(int(std::ceil(mask[n].w * scale)) + 2, int(std::ceil(mask[n].h * scale)) + 2);
        }
    }
    // Call after the atlas is built and before the renderer uploads it.
    void bake(ImFontAtlas& atlas) {
        unsigned char* rgba = nullptr;
        int width = 0, height = 0;
        atlas.GetTexDataAsRGBA32(&rgba, &width, &height);
        std::vector<float> letters;
        int lettersW = 0, lettersH = 0;
        for (int n = 0; n < count; ++n) {
            const auto& rect = *atlas.GetCustomRectByIndex(rects[n]);
            const float scale = n == wordmarkGlow ? .5f : density;
            const int w = rect.Width - 2, h = rect.Height - 2;
            std::vector<float> value(std::size_t(w) * h);
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x) {
                    const float px = mask[n].x + (x + .5f) / scale, py = mask[n].y + (y + .5f) / scale;
                    float& out = value[std::size_t(y) * w + x];
                    if (n < wordmark) {
                        const float grid = icons::grid_size / (job(n).size * video);
                        out = coverage(*job(n).icon, 12 + (px - job(n).dx) * grid, 12 + (py - job(n).dy) * grid, scale / grid, job(n).stroke);
                    } else
                        out = letter(px * .75f + .5f, py * .75f + .25f, scale * video);
                }
            if (n == wordmarkGlow)
                blur(value, w, h, glow * .5f * scale);
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x) {
                    auto* pixel = rgba + 4 * ((rect.Y + 1 + y) * std::size_t(width) + rect.X + 1 + x);
                    pixel[0] = pixel[1] = pixel[2] = 255;
                    pixel[3] = static_cast<unsigned char>(std::clamp(value[std::size_t(y) * w + x], 0.f, 1.f) * 255 + .5f);
                }
            mask[n].w = w / scale;
            mask[n].h = h / scale;
            mask[n].from = {(rect.X + 1.f) / width, (rect.Y + 1.f) / height};
            mask[n].to = {(rect.X + 1.f + w) / width, (rect.Y + 1.f + h) / height};
        }
    }

  private:
    static float letter(float px, float py, float scale) {
        float best = 0;
        for (const auto& glyph : studio::wordmark::letters_measured) {
            bool inside = false;
            float distance = 1e9f;
            for (int c = 0; c < glyph.count; ++c)
                distance = std::min(distance, polygonDistance(px, py, glyph.contours[c].xy, glyph.contours[c].count, inside));
            best = std::max(best, std::clamp(.5f + (inside ? distance : -distance) * scale, 0.f, 1.f));
        }
        return best;
    }
    static void blur(std::vector<float>& value, int w, int h, float sigma) {
        const int reach = int(std::ceil(sigma * 3));
        std::vector<float> weight(reach + 1), line(std::size_t(std::max(w, h)));
        float sum = 0;
        for (int i = 0; i <= reach; ++i)
            sum += (weight[i] = std::exp(-.5f * i * i / (sigma * sigma))) * (i ? 2 : 1);
        auto pass = [&](std::size_t start, std::size_t step, int length) {
            for (int i = 0; i < length; ++i) {
                float total = 0;
                for (int k = -reach; k <= reach; ++k)
                    if (i + k >= 0 && i + k < length)
                        total += weight[std::abs(k)] * value[start + step * (i + k)];
                line[i] = total / sum;
            }
            for (int i = 0; i < length; ++i)
                value[start + step * i] = line[i];
        };
        for (int y = 0; y < h; ++y)
            pass(std::size_t(y) * w, 1, w);
        for (int x = 0; x < w; ++x)
            pass(x, w, h);
    }
};
} // namespace studio::ink
