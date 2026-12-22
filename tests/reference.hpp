#pragma once
// Repeats the recording: the cue file holds what was read from the video, frame by frame.
// Usage: Strata.exe --compare <cues> <first> <last> <step>, pictures go to stdout.
#include "../src/ui/screen.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace tests {
using namespace studio;
struct Reference {
    static constexpr float rate = 60000.f / 1001.f;
    struct Cue { int frame; std::string what; float v[4]{}; };
    std::vector<Cue> cues;
    std::size_t next = 0;
    int first = 0, last = 0, every = 1;
    V cursor{-100, -100}, behind{-100, -100};
    bool pressed = false;

    bool open(std::wstring_view arguments) {
        std::wistringstream in{std::wstring(arguments)};
        std::wstring file;
        if (!(in >> file >> first >> last >> every))
            return false;
        std::ifstream f(file.c_str());
        for (std::string line; std::getline(f, line);) {
            std::istringstream s(line);
            Cue c;
            if (!(s >> c.frame >> c.what))
                continue;
            for (float& v : c.v)
                s >> v;
            cues.push_back(c);
        }
        return !cues.empty();
    }
    bool wanted(int frame) const { return frame >= first && (frame - first) % every == 0; }
    void step(Screen& m, ImGuiIO& io, int frame) {
        for (; next < cues.size() && cues[next].frame <= frame; ++next) {
            const auto& c = cues[next];
            if (c.what == "cursor") cursor = {c.v[0], c.v[1]};
            else if (c.what == "down") pressed = true;
            else if (c.what == "up") pressed = false;
            else if (c.what == "turn") m.turnGoal = c.v[0];
            else if (c.what == "page") m.show(int(c.v[0]), int(c.v[1]));
            else if (c.what == "accent") m.accent = {c.v[0], c.v[1], c.v[2]};
            else if (c.what == "dark") m.dark = c.v[0] > 0;
            else if (c.what == "clock") m.clock = c.v[0];
            else if (c.what == "goal") m.state(Controls::identity(0, 0, int(c.v[0]))).goal = c.v[1];
            else if (c.what == "check") m.state(Controls::identity(0, 0, int(c.v[0]))).on = c.v[1] > 0;
            else if (c.what == "key") { m.state(Controls::identity(0, 0, int(c.v[0]))).key = "LeftAlt"; m.listening = -1; }
            else if (c.what == "listen") m.listening = Controls::identity(0, 0, int(c.v[0]));
            else if (c.what == "settle") { for (int n = 0; n < 24; ++n) { auto& s = m.state(Controls::identity(0, 0, n)); s.lit = s.on; s.value = s.goal; } }
        }
        // The recording shows the pointer one frame ahead of what the window makes of it.
        io.AddMousePosEvent(behind.x, behind.y);
        behind = cursor;
        io.AddMouseButtonEvent(0, pressed);
    }
};
} // namespace tests
