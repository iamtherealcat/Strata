#pragma once
#include "../widgets/controls.hpp"

namespace studio {
// The whole menu. One call to draw() per frame; the host lights the glass afterwards with light().
struct Screen : Controls {
    explicit Screen(Kit& kit) : Controls(kit) { std::snprintf(name, sizeof name, "Strata##%p", static_cast<void*>(this)); }
    int page = 0, sub = 0;          // selected entry of the wheel and of the title bar
    bool dark = false;
    bool close = false, drag = false; // requests to the host
    float clock = 0;                // seconds, drives the drift of the reflections

    void go(int to) { show(to, 0); }
    void secondary(int to) { show(page, to); }
    void show(int toPage, int toSub);
    void draw(V origin = {0, 0}, float scale = 1);

    // What the glass texture needs to know
    struct Light { float angle, night; C accent; };
    Light light() const;
    float pageOpacity() const { return visible; }
    // Text is being typed or a key is awaited: the host keeps its shortcuts to itself.
    bool wantsKeys() const { return listening >= 0 || (picker.open && picker.edit); }

  private:
    int shownPage = 0, shownSub = 0; // contents on screen, follow after the fade
    float visible = 1;
    bool leaving = false;
    float theme = 0;
    std::array<float, 3> tabLight{1};
    float swatchHover = 0;
    char name[32];                   // one ImGui window per menu

    void header();
    void wordmark();
    void contents();
    void animate();
};
} // namespace studio
