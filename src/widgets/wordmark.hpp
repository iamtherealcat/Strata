// STRATA wordmark, redrawn from the screen recording. Generated; window coordinates, 1 unit = 1 px at native scale.
// All outlines are straight-edged polygons (the corners are chamfers, no curves), so they stay exact at any scale.
// Points are x,y pairs, closed implicitly (last point joins the first). Outer contours run clockwise on screen (y down),
// holes counter-clockwise: fill with the non-zero or the even-odd rule. The outer contours are concave.
#pragma once

namespace studio::wordmark {

struct Contour { const float* xy; int count; bool hole; };            // count = number of points
struct Letter { char glyph; const Contour* contours; int count; };

inline constexpr float left = 26.014f, top = 19.594f, right = 186.049f, bottom = 40.907f;  // bounds of the measured outlines

// ---- same letter = same outline, moved (T by 78.863, A by 51.385) ----
inline constexpr float s[] = {
    53.134f,24.271f, 35.093f,24.271f, 34.041f,28.077f, 51.597f,28.077f, 54.798f,31.226f, 53.193f,37.034f,
    48.528f,40.907f, 26.014f,40.907f, 27.749f,36.185f, 47.262f,36.185f, 48.640f,32.436f, 31.704f,32.436f,
    27.785f,28.409f, 29.238f,23.149f, 34.108f,19.594f, 54.853f,19.594f};
inline constexpr Contour s_contours[] = {{s, 16, false}};

inline constexpr float t1[] = {
    58.430f,19.594f, 81.144f,19.594f, 79.425f,24.271f, 71.312f,24.271f, 66.715f,40.907f, 60.966f,40.907f,
    65.563f,24.271f, 56.712f,24.271f};
inline constexpr Contour t1_contours[] = {{t1, 8, false}};

inline constexpr float r[] = {
    78.041f,40.907f, 83.930f,19.594f, 102.016f,19.594f, 106.200f,23.807f, 104.533f,29.837f, 99.958f,32.498f,
    105.041f,40.907f, 97.980f,40.907f, 92.895f,32.774f, 86.188f,32.774f, 83.941f,40.907f};
inline constexpr float r_hole[] = {
    88.571f,24.271f, 87.400f,28.506f, 97.982f,28.506f, 99.210f,27.544f, 99.848f,25.233f, 99.152f,24.271f};
inline constexpr Contour r_contours[] = {{r, 11, false}, {r_hole, 6, true}};

inline constexpr float a1[] = {
    104.617f,40.907f, 118.261f,19.594f, 125.952f,19.594f, 134.298f,40.907f, 128.055f,40.907f, 126.584f,37.148f,
    113.404f,37.148f, 110.998f,40.907f};
inline constexpr float a1_hole[] = {
    121.537f,23.904f, 115.922f,32.798f, 125.048f,32.798f};
inline constexpr Contour a1_contours[] = {{a1, 8, false}, {a1_hole, 3, true}};

inline constexpr float t2[] = {
    137.293f,19.594f, 160.007f,19.594f, 158.288f,24.271f, 150.175f,24.271f, 145.578f,40.907f, 139.829f,40.907f,
    144.426f,24.271f, 135.575f,24.271f};
inline constexpr Contour t2_contours[] = {{t2, 8, false}};

inline constexpr float a2[] = {
    156.002f,40.907f, 169.646f,19.594f, 177.337f,19.594f, 185.683f,40.907f, 179.440f,40.907f, 177.969f,37.148f,
    164.789f,37.148f, 162.383f,40.907f};
inline constexpr float a2_hole[] = {
    172.922f,23.904f, 167.307f,32.798f, 176.433f,32.798f};
inline constexpr Contour a2_contours[] = {{a2, 8, false}, {a2_hole, 3, true}};

// ---- as measured: in the recording the second T and the second A are wider than the first ones ----
inline constexpr float measured_t1[] = {
    58.947f,19.594f, 80.752f,19.594f, 79.033f,24.271f, 71.286f,24.271f, 66.689f,40.907f, 60.940f,40.907f,
    65.537f,24.271f, 57.228f,24.271f};
inline constexpr Contour measured_t1_contours[] = {{measured_t1, 8, false}};

inline constexpr float measured_a1[] = {
    104.819f,40.907f, 118.455f,19.594f, 125.862f,19.594f, 133.909f,40.907f, 127.819f,40.907f, 126.400f,37.148f,
    113.644f,37.148f, 111.240f,40.907f};
inline constexpr float measured_a1_hole[] = {
    121.631f,23.989f, 116.045f,32.798f, 125.060f,32.798f};
inline constexpr Contour measured_a1_contours[] = {{measured_a1, 8, false}, {measured_a1_hole, 3, true}};

inline constexpr float measured_t2[] = {
    136.792f,19.594f, 160.403f,19.594f, 158.684f,24.271f, 150.198f,24.271f, 145.601f,40.907f, 139.853f,40.907f,
    144.450f,24.271f, 135.073f,24.271f};
inline constexpr Contour measured_t2_contours[] = {{measured_t2, 8, false}};

inline constexpr float measured_a2[] = {
    155.821f,40.907f, 169.460f,19.594f, 177.413f,19.594f, 186.049f,40.907f, 179.660f,40.907f, 178.137f,37.148f,
    164.550f,37.148f, 162.145f,40.907f};
inline constexpr float measured_a2_hole[] = {
    172.871f,23.833f, 167.116f,32.798f, 176.453f,32.798f};
inline constexpr Contour measured_a2_contours[] = {{measured_a2, 8, false}, {measured_a2_hole, 3, true}};

// letters: shared T and A outline. letters_measured: closest to the recording.
inline constexpr Letter letters[6] = {
    {'S', s_contours, 1},
    {'T', t1_contours, 1},
    {'R', r_contours, 2},
    {'A', a1_contours, 2},
    {'T', t2_contours, 1},
    {'A', a2_contours, 2},
};

inline constexpr Letter letters_measured[6] = {
    {'S', s_contours, 1},
    {'T', measured_t1_contours, 1},
    {'R', r_contours, 2},
    {'A', measured_a1_contours, 2},
    {'T', measured_t2_contours, 1},
    {'A', measured_a2_contours, 2},
};

} // namespace studio::wordmark
