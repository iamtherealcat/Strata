#pragma once
// Everything the widgets need from the host: fonts and icon masks at the current scale, and the lit glass texture.
#include "ink.hpp"
#include "imgui.h"
#include <array>
#include <cstddef>
#include <span>

namespace studio {
enum Face : int { label, field, heading, tiny, narrow, faces };

struct Kit {
    std::array<ImFont*, faces> font{};
    ink::Set ink;
    float density = 0;              // texture pixels per menu pixel
    ImTextureID glass{};            // sprite atlas, lit once per frame
    ImTextureID backdrop{};         // optional: blurred picture behind the menu. Without it the window stays translucent.
    ImDrawCallback smooth = nullptr; // binds a sampler that uses the mip levels of the glass texture
    void* renderer = nullptr;

    static constexpr float sizes[faces] = {18.f, 16.f, 23.f, 15.f, 17.f};
    using Fonts = std::array<std::span<const std::byte>, faces>;
    // Fills an empty atlas. The bytes of the fonts have to stay alive until the atlas is built here.
    bool build(ImFontAtlas& atlas, const Fonts& bytes, float scale) {
        density = scale;
        const bool whole = std::fabs(scale - std::round(scale)) < .001f;
        for (int n = 0; n < faces; ++n) {
            ImFontConfig config;
            config.FontDataOwnedByAtlas = false;
            config.OversampleH = whole ? 1 : 2;
            config.OversampleV = 1;
            font[n] = bytes[n].empty() ? nullptr : atlas.AddFontFromMemoryTTF(const_cast<std::byte*>(bytes[n].data()), int(bytes[n].size()), sizes[n] * scale, &config, atlas.GetGlyphRangesCyrillic());
            if (!font[n])
                return false;
        }
        atlas.TexDesiredWidth = scale > 2.5f ? 4096 : 2048;
        ink.reserve(atlas, scale < 2 ? scale * 2 : scale);
        if (!atlas.Build())
            return false;
        ink.bake(atlas);
        return true;
    }
};
} // namespace studio
