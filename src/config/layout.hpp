#pragma once
// All measures are pixels of the 1128 x 736 window (100 %). The recording shows it reduced to 75 %.
namespace studio {
inline constexpr int W = 1128, H = 736;

namespace layout {
inline constexpr float header = 77.f;                // line below the title bar
inline constexpr float wordmarkLine = 266.f;         // faint vertical line right of the wordmark
// Light along the lower edge of the title bar: white, opacity / 255 in the four rows above the line, one column per 40 pixels
inline constexpr float edgeFirst = 20.f, edgeStep = 40.f;
inline constexpr unsigned char edge[4][28] = {
    {1, 3, 7, 10, 9, 7, 10, 15, 19, 26, 34, 39, 39, 36, 30, 24, 20, 15, 14, 13, 13, 14, 15, 14, 14, 11, 5, 1},
    {4, 7, 13, 15, 16, 19, 27, 34, 43, 50, 57, 69, 71, 66, 55, 43, 39, 36, 32, 28, 27, 27, 27, 27, 28, 26, 17, 7},
    {1, 4, 9, 13, 13, 12, 13, 18, 24, 33, 42, 46, 47, 42, 33, 27, 22, 17, 13, 14, 13, 14, 15, 15, 14, 13, 11, 3},
    {2, 3, 6, 8, 8, 8, 13, 19, 25, 31, 37, 43, 45, 44, 37, 28, 24, 22, 21, 19, 16, 18, 19, 18, 17, 15, 9, 2},
};
inline constexpr unsigned char edgeDay[28] = {70, 54, 30, 17, 15, 23, 13, 14, 23, 43, 53, 59, 56, 47, 35, 21, 25, 25, 26, 20, 19, 30, 41, 43, 41, 47, 70, 70}; // share of it in the light theme, per cent

// Wheel: slot angle = first + step * slot, slot 0 ... 4 are visible.
inline constexpr float wheelX = -187.6f, wheelY = 405.f;
inline constexpr float wheelFirst = -.787667f;       // -45.13 degrees
inline constexpr float wheelStep = .378213f;         // 21.67 degrees
inline constexpr float wheelTilt = -.0671952f;       // labels lean by this much per notch ...
inline constexpr float wheelTiltMax = -.1247910f;    // ... up to -7.15 degrees
inline constexpr int wheelLast = 3;                  // eight entries, five of them visible

// Title bar
struct Box { float x, y, w, h; };
inline constexpr Box tabs[] = {{286.9f, 14.4f, 159.3f, 50.5f}, {451.9f, 14.4f, 159.4f, 50.5f}, {617.f, 14.4f, 159.3f, 50.5f}};
inline constexpr Box swatch{959.f, 21.4f, 45.6f, 35.f};
inline constexpr Box themeSwitch{1015.5f, 21.6f, 81.5f, 34.7f};

// Light that the frame throws onto the title bar: position and strength in percent of white, night. Day has three quarters of it.
inline constexpr float gleam[][2] = {{17, 3}, {40, 5.5f}, {80, 9.5f}, {120, 11}, {240, 12}, {400, 12.5f}, {440, 17}, {520, 16}, {600, 15}, {660, 11}, {760, 13}, {1000, 13.5f}, {1040, 12}, {1080, 6.5f}, {1105, 3}};
inline constexpr float gleamRow[][2] = {{12.f, 0}, {12.8f, 1}, {15.8f, 1}, {16.6f, 0}};

// Panes. Rows sit on a grid: centre of row n = first + n * pitch.
struct Frame {
    float x0, y0, x1, y1;
    float plate, plateY, plateScale; // length, offset and height of the title plate
    float title, titleY;     // pen and baseline of the title
    float line;              // upper edge of the line below the title strip, one pixel high
    float left, right;       // sliders and controls end here
    float label;             // pen of the labels
    float field;             // width of a drop-down
    float button;            // width of a colour button
    float first, pitch;
};
enum Place : unsigned char { targeting, profile, behavior, leftTall, leftTop, leftBottom, rightTall, rightTop, rightBottom };
inline constexpr Frame frames[] = {
    {189.f, 104.8f, 639.7f, 691.9f, 245.6f, 0.f, 1.f, 227.f, 123.f, 139.f, 222.2f, 614.1f, 221.f, 159.f, 28.7f, 0.f, 0.f},
    {654.1f, 104.8f, 1096.6f, 349.4f, 233.7f, 0.f, 1.f, 692.f, 123.f, 139.f, 678.9f, 1076.42f, 678.f, 173.6f, 28.7f, 0.f, 0.f},
    {654.1f, 369.9f, 1096.6f, 691.9f, 237.5f, 1.2f, .953f, 692.f, 389.f, 403.f, 678.9f, 1076.42f, 678.f, 173.6f, 28.7f, 0.f, 0.f},
    {189.f, 104.8f, 639.7f, 691.9f, 243.7f, -1.6f, 1.f, 227.f, 122.f, 138.f, 222.2f, 619.5f, 221.f, 164.f, 58.6f, 170.33f, 43.49f},
    {189.f, 104.8f, 639.7f, 387.9f, 243.7f, -1.6f, 1.f, 227.f, 122.f, 138.f, 222.2f, 619.5f, 221.f, 164.f, 58.6f, 170.26f, 36.f},
    {189.f, 408.5f, 639.7f, 691.9f, 243.7f, -1.6f, 1.f, 227.f, 426.f, 441.5f, 222.2f, 619.5f, 221.f, 164.f, 58.6f, 474.07f, 36.f},
    {654.1f, 104.8f, 1096.6f, 691.9f, 243.7f, -1.6f, 1.f, 692.f, 122.f, 138.f, 678.9f, 1076.42f, 678.f, 164.f, 58.6f, 170.33f, 43.49f},
    {654.1f, 104.8f, 1096.6f, 387.9f, 243.7f, -1.6f, 1.f, 692.f, 122.f, 138.f, 678.9f, 1076.42f, 678.f, 164.f, 58.6f, 170.26f, 36.f},
    {654.1f, 408.5f, 1096.6f, 691.9f, 243.7f, -1.6f, 1.f, 692.f, 426.f, 441.5f, 678.9f, 1076.42f, 678.f, 164.f, 58.6f, 474.07f, 36.f},
};
} // namespace layout
} // namespace studio
