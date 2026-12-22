#pragma once
// Timing measured in the recording (59.94 fps). Rates belong to v += (goal - v) * (1 - exp(-rate * dt)).
namespace studio::motion {
inline constexpr float control = 12.f;      // check boxes, lit wheel segment
inline constexpr float slider = 11.f;
inline constexpr float wheel = 13.f;        // turn of the wheel
inline constexpr float tab = 13.f;          // crossfade of the title bar tabs
inline constexpr float theme = 11.f;        // day / night
inline constexpr float chevronOpen = 22.f, chevronClose = 11.f; // arrow of a drop-down
inline constexpr float keyRim = 13.f;       // key button while it waits
inline constexpr float hoverRim = 22.f;     // rim of drop-down and key button
inline constexpr float pageOut = .12f, pageIn = .18f;       // linear
inline constexpr float listOpen = .22f, listClose = .165f;  // eased with 1 - (1 - p)^2
inline constexpr float pickerOpen = .17f, pickerClose = .15f;
inline constexpr float drift = 20.f;        // seconds the light needs for one round through the glass
inline constexpr float driftStart = 2.613f; // its angle at the start of the recording, backwards
// Several glass layers fade together, so glass looks denser than one layer at the same opacity.
inline constexpr float stackControls = 1.5f, stackCheck = 1.6f, stackSegment = 3.5f, stackRow = 1.85f;
} // namespace studio::motion
