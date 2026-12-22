#pragma once
// Pages of the menu. "Seen" sheets carry the wording of the recording, the others were never opened there and are free additions.
#include "layout.hpp"
#include <array>
#include <span>

namespace studio {
enum class Kind : unsigned char { check, slider, choice, key, colour };
struct Item {
    Kind kind;
    float value;                 // check 0/1, slider value, choice index
    const char* text;            // slider: unit, choice: options, key: name
    float low = 0, high = 1;
    float y = 0;                 // centre of the row where the page has no grid
};
struct Sheet {
    enum Plan : unsigned char { combat, splitTall, splitSplit, tallSplit } plan;
    bool seen;
    std::array<const char*, 4> titles;
    std::array<const char*, 24> labels;
};
struct Page {
    const char* name;
    std::array<const char*, 3> tabs;
    std::array<Sheet, 3> sheets;
};
struct Group { layout::Place place; int first, count; };

namespace content {
inline constexpr const char* automatic = "Automatic|Manual|Nearest";
inline constexpr const char* outline = "Outline|Filled|Glow";
inline constexpr const char* balanced = "Balanced|Fast|Smooth";
inline constexpr const char* update = "Automatic|Every frame|Interval";
inline constexpr const char* preset = "Automatic|Default|Custom";

// Combat / Targets has its own rows and uneven steps.
inline constexpr std::array<Item, 24> combat{{
    {Kind::check, 1, "", 0, 1, 165.54f}, {Kind::check, 0, "", 0, 1, 200.2f}, {Kind::check, 0, "", 0, 1, 234.93f}, {Kind::check, 0, "", 0, 1, 269.65f},
    {Kind::check, 1, "", 0, 1, 304.46f}, {Kind::slider, 45, "", 0, 180, 340.9f}, {Kind::choice, 0, "Automatic|Distance|Health", 0, 1, 387.68f},
    {Kind::check, 1, "", 0, 1, 423.71f}, {Kind::choice, 0, balanced, 0, 1, 460.78f}, {Kind::slider, 100, " ms", 0, 1024, 495.29f},
    {Kind::slider, 3, "", 1, 16, 542.6f}, {Kind::slider, 90, " deg", 1, 180, 586.81f}, {Kind::slider, 250, " ms", 0, 1500, 631.19f},
    {Kind::choice, 0, "Default|Custom|Temporary", 0, 1, 167.56f}, {Kind::key, 0, "Mouse 4", 0, 1, 204.98f}, {Kind::check, 1, "", 0, 1, 242.39f},
    {Kind::choice, 0, outline, 0, 1, 279.97f}, {Kind::colour, 0, "", 0, 1, 315.29f}, {Kind::slider, 50, "%", 0, 100, 426.01f},
    {Kind::slider, 250, " ms", 0, 1500, 474.79f}, {Kind::slider, 5.93f, "", 0, 30, 523.6f}, {Kind::check, 1, "", 0, 1, 574.57f},
    {Kind::check, 0, "", 0, 1, 611.37f}, {Kind::choice, 0, "Adaptive|Linear|Off", 0, 1, 648.72f}}};
// All other pages share one pattern.
inline constexpr std::array<Item, 24> common{{
    {Kind::check, 1, ""}, {Kind::check, 0, ""}, {Kind::slider, 45, "", 0, 180}, {Kind::choice, 0, automatic}, {Kind::check, 0, ""}, {Kind::slider, 3, "", 1, 16},
    {Kind::key, 0, "Mouse 4"}, {Kind::check, 1, ""}, {Kind::choice, 0, outline}, {Kind::colour, 0, ""}, {Kind::check, 1, ""}, {Kind::slider, 90, "", 1, 180},
    {Kind::check, 1, ""}, {Kind::slider, 100, " ms", 0, 1000}, {Kind::slider, 50, "%", 0, 100}, {Kind::choice, 0, balanced}, {Kind::check, 0, ""}, {Kind::choice, 0, preset},
    {Kind::slider, 250, " ms", 0, 1500}, {Kind::slider, 5.93f, "", 0, 30}, {Kind::check, 0, ""}, {Kind::choice, 0, update}, {Kind::check, 1, ""}, {Kind::slider, 250, " ms", 0, 1520}}};
// The first delay of a half pane reaches a little further.
inline constexpr Item halfDelay{Kind::slider, 100, " ms", 0, 1024};
inline constexpr Item displayDistance{Kind::slider, 45, "", 0, 500}; // Visuals / Players, third row

inline constexpr Group combatPlan[] = {{layout::targeting, 0, 13}, {layout::profile, 13, 5}, {layout::behavior, 18, 6}};
inline constexpr Group splitTall[] = {{layout::leftTop, 0, 6}, {layout::leftBottom, 6, 6}, {layout::rightTall, 12, 12}};
inline constexpr Group splitSplit[] = {{layout::leftTop, 0, 6}, {layout::leftBottom, 6, 6}, {layout::rightTop, 12, 6}, {layout::rightBottom, 18, 6}};
inline constexpr Group tallSplit[] = {{layout::leftTall, 0, 12}, {layout::rightTop, 12, 6}, {layout::rightBottom, 18, 6}};
inline std::span<const Group> plan(const Sheet& s) {
    switch (s.plan) {
    case Sheet::combat: return combatPlan;
    case Sheet::splitTall: return splitTall;
    case Sheet::splitSplit: return splitSplit;
    default: return tallSplit;
    }
}

inline constexpr std::array<Page, 8> pages{{
    {"Combat", {"Targets", "Response", "Limits"}, {{
        {Sheet::combat, true, {"TARGETING", "PROFILE", "BEHAVIOR"}, {
            "Visible Targets", "Skip Teammates", "Prefer Nearest", "Prefer Center", "Auto Switch Target", "Detection Radius", "Target Priority",
            "Keep Current Target", "Response Policy", "Transition Delay", "Max Targets", "FOV Angle", "Lock Time",
            "Profile Mode", "Activation Key", "Target Highlight", "Highlight Style", "Highlight Color",
            "Profile Strength", "Indicator Fade", "Smoothing", "Recoil Compensation", "Maintain on Damage", "Move Prediction"}},
        {Sheet::splitTall, true, {"Response", "ACTIVATION", "TIMING"}, {
            "Smooth transitions", "Follow movement", "Response speed", "Selection mode", "Prefer nearest", "Item limit",
            "Activation key", "Response hint", "Highlight style", "Highlight color", "Keep current target", "Display range",
            "Auto switch", "Response delay", "Profile strength", "Transition policy", "Adaptive response", "Profile preset",
            "Indicator fade", "Smoothing", "Maintain on damage", "Update mode", "Respect manual input", "State duration"}},
        {Sheet::splitTall, false, {"Limits", "SAFETY", "THRESHOLDS"}, {
            "Limit active range", "Ignore blocked paths", "Minimum range", "Limit mode", "Pause while reloading", "Shot limit",
            "Release key", "Show limit hint", "Notice style", "Notice color", "Stop at the limit", "Display range",
            "Adaptive limits", "Reaction limit", "Strength limit", "Limit policy", "Round values", "Limit preset",
            "Release fade", "Damping", "Limit on low health", "Update mode", "Respect manual input", "Hold duration"}}}}},
    {"Visuals", {"Players", "World", "Appearance"}, {{
        {Sheet::splitTall, true, {"Players", "HIGHLIGHT", "VISIBILITY"}, {
            "Player display", "Visible only", "Display distance", "Selection mode", "Prefer nearest", "Item limit",
            "Activation key", "Highlight players", "Highlight style", "Highlight color", "Remember selection", "Display range",
            "Fade distant markers", "Update delay", "Display opacity", "Transition policy", "Show labels", "Profile preset",
            "Indicator fade", "Smoothing", "Team colors", "Update mode", "Adaptive opacity", "State duration"}},
        {Sheet::splitSplit, false, {"World", "LIGHT", "OBJECTS", "WEATHER"}, {
            "World display", "Visible only", "World distance", "Detail mode", "Prefer nearest", "Item limit",
            "Activation key", "Ambient light", "Light style", "Light color", "Remember lighting", "Light range",
            "Object markers", "Update delay", "Marker opacity", "Transition policy", "Show names", "Marker preset",
            "Weather fade", "Smoothing", "Calm weather", "Update mode", "Clear sky", "State duration"}},
        {Sheet::tallSplit, false, {"Appearance", "OUTLINE", "MOTION"}, {
            "Glass markers", "Compact markers", "Marker size", "Marker shape", "Align to edges", "Line width",
            "Preview key", "Show preview", "Marker style", "Marker color", "Remember appearance", "Display range",
            "Soft outline", "Outline delay", "Outline opacity", "Outline policy", "Inner outline", "Outline preset",
            "Marker fade", "Smoothing", "Reduce motion", "Update mode", "Animate markers", "State duration"}}}}},
    {"Movement", {"Motion", "Timing", "Bindings"}, {{
        {Sheet::splitSplit, true, {"Motion", "INPUT", "TIMING", "ASSISTANCE"}, {
            "Movement profile", "Respect manual input", "Input threshold", "Selection mode", "Prefer nearest", "Item limit",
            "Activation key", "Show active mode", "Highlight style", "Highlight color", "Restore last mode", "Display range",
            "Adaptive timing", "Action delay", "Profile strength", "Transition policy", "Smooth updates", "Profile preset",
            "Resume delay", "Smoothing", "Pause while typing", "Update mode", "Stable intervals", "State duration"}},
        {Sheet::splitTall, false, {"Timing", "INTERVALS", "SEQUENCE"}, {
            "Fixed timing", "Follow frame rate", "Base interval", "Timing mode", "Prefer short steps", "Step limit",
            "Sync key", "Show timing", "Timing style", "Timing color", "Keep rhythm", "Display range",
            "Adaptive sequence", "Start delay", "Sequence strength", "Transition policy", "Skip missed steps", "Sequence preset",
            "Release fade", "Smoothing", "Pause while typing", "Update mode", "Stable intervals", "State duration"}},
        {Sheet::tallSplit, false, {"Bindings", "MODIFIERS", "RELEASE"}, {
            "Movement bindings", "Ignore repeated input", "Hold threshold", "Binding mode", "Prefer last input", "Input limit",
            "Movement key", "Show pressed keys", "Key style", "Key color", "Remember bindings", "Display range",
            "Use modifiers", "Modifier delay", "Modifier strength", "Modifier policy", "Swap modifiers", "Modifier preset",
            "Release delay", "Smoothing", "Release while typing", "Update mode", "Confirm release", "State duration"}}}}},
    {"Misc", {"Interface", "Session", "Feedback"}, {{
        {Sheet::tallSplit, true, {"Interface", "SESSION", "TRANSITIONS"}, {
            "Show interface hints", "Reduce idle updates", "Update interval", "Selection mode", "Prefer nearest", "Item limit",
            "Activation key", "Show mode hint", "Highlight style", "Highlight color", "Remember panel states", "Display range",
            "Confirm changes", "Transition delay", "Feedback opacity", "Transition policy", "Adaptive updates", "Profile preset",
            "Hint duration", "Smoothing", "Restore session", "Update mode", "Compact hints", "State duration"}},
        {Sheet::splitSplit, false, {"Session", "HISTORY", "NOTICES", "PRIVACY"}, {
            "Restore last session", "Start minimized", "Save interval", "Session mode", "Prefer recent", "Session limit",
            "Session key", "Show history", "History style", "History color", "Remember window", "History range",
            "Session notices", "Notice delay", "Notice opacity", "Notice policy", "Group notices", "Notice preset",
            "Lock delay", "Smoothing", "Hide user name", "Update mode", "Hide in captures", "State duration"}},
        {Sheet::splitTall, false, {"Feedback", "SOUND", "NOTIFICATIONS"}, {
            "Visual feedback", "Reduced feedback", "Feedback strength", "Feedback mode", "Prefer subtle", "Queue limit",
            "Mute key", "Play sounds", "Sound style", "Feedback color", "Remember volume", "Volume range",
            "Show notifications", "Notification delay", "Notification opacity", "Notification policy", "Stack upwards", "Notification preset",
            "Notification fade", "Smoothing", "Only when active", "Update mode", "Compact layout", "Display duration"}}}}},
    {"Configs", {"Profiles", "Autosave", "Sharing"}, {{
        {Sheet::splitTall, false, {"Profiles", "QUICK ACCESS", "CONTENTS"}, {
            "Load last profile", "Load per game", "Profile slots", "Active profile", "Sort by name", "Recent limit",
            "Quick load key", "Show active profile", "Profile style", "Profile color", "Confirm loading", "Display range",
            "Include combat", "Load delay", "Blend strength", "Conflict policy", "Skip key bindings", "Profile preset",
            "Load fade", "Smoothing", "Lock profile", "Update mode", "Include appearance", "State duration"}},
        {Sheet::splitSplit, false, {"Autosave", "BACKUP", "TRIGGERS", "CLEANUP"}, {
            "Save automatically", "Save on every change", "Save interval", "Save mode", "Prefer last slot", "Version limit",
            "Quick save key", "Create backups", "Backup style", "Backup color", "Remember folder", "Backup range",
            "Save on exit", "Save delay", "Compression", "Save policy", "Save while playing", "Save preset",
            "Cleanup delay", "Smoothing", "Remove old copies", "Update mode", "Keep favorites", "State duration"}},
        {Sheet::tallSplit, false, {"Sharing", "IMPORT", "EXPORT"}, {
            "Allow sharing", "Share without keys", "Code length", "Share mode", "Prefer short codes", "Share limit",
            "Share key", "Show share code", "Code style", "Code color", "Remember shares", "Display range",
            "Check on import", "Import delay", "Merge strength", "Import policy", "Replace profile", "Import preset",
            "Export delay", "Smoothing", "Export key bindings", "Update mode", "Export appearance", "State duration"}}}}},
    {"HUD", {"Overlay", "Widgets", "Layout"}, {{
        {Sheet::splitTall, false, {"Overlay", "WATERMARK", "ELEMENTS"}, {
            "Show overlay", "Hide in menus", "Overlay scale", "Overlay mode", "Prefer compact", "Item limit",
            "Overlay key", "Show watermark", "Watermark style", "Watermark color", "Remember overlay", "Display range",
            "Show frame rate", "Refresh delay", "Overlay opacity", "Transition policy", "Show latency", "Overlay preset",
            "Overlay fade", "Smoothing", "Blur background", "Update mode", "Rounded values", "State duration"}},
        {Sheet::splitSplit, false, {"Widgets", "KEY LIST", "STATUS", "RADAR"}, {
            "Show widgets", "Lock widgets", "Widget scale", "Widget mode", "Snap to edges", "Widget limit",
            "Widget key", "Show key list", "List style", "List color", "Remember widgets", "Display range",
            "Show status", "Status delay", "Status opacity", "Status policy", "Show icons only", "Status preset",
            "Radar fade", "Smoothing", "Rotate radar", "Update mode", "Show radar", "State duration"}},
        {Sheet::tallSplit, false, {"Layout", "SPACING", "ANCHORS"}, {
            "Free placement", "Align to grid", "Grid size", "Layout mode", "Prefer left side", "Column limit",
            "Edit key", "Show guides", "Guide style", "Guide color", "Remember layout", "Display range",
            "Even spacing", "Settle delay", "Spacing", "Layout policy", "Tight spacing", "Layout preset",
            "Anchor fade", "Smoothing", "Anchor to center", "Update mode", "Keep on screen", "State duration"}}}}},
    {"Bindings", {"General", "Combat", "Interface"}, {{
        {Sheet::splitTall, false, {"General", "MENU", "BEHAVIOR"}, {
            "Enable bindings", "Hold to activate", "Hold threshold", "Binding mode", "Prefer last input", "Binding limit",
            "Menu key", "Show active keys", "Key style", "Key color", "Remember states", "Display range",
            "Allow combinations", "Input delay", "Trigger strength", "Conflict policy", "Ignore while typing", "Binding preset",
            "Release fade", "Smoothing", "Toggle on release", "Update mode", "Respect manual input", "State duration"}},
        {Sheet::splitSplit, false, {"Combat", "RELEASE", "SWITCHES", "PROFILES"}, {
            "Combat bindings", "Hold to activate", "Hold threshold", "Binding mode", "Prefer last input", "Binding limit",
            "Combat key", "Show active keys", "Key style", "Key color", "Release on death", "Display range",
            "Switch target", "Switch delay", "Trigger strength", "Switch policy", "Reverse order", "Switch preset",
            "Profile delay", "Smoothing", "Cycle profiles", "Update mode", "Confirm profile", "State duration"}},
        {Sheet::tallSplit, false, {"Interface", "NAVIGATION", "WINDOW"}, {
            "Interface bindings", "Invert wheel", "Wheel speed", "Binding mode", "Prefer keyboard", "Binding limit",
            "Navigation key", "Show shortcuts", "Shortcut style", "Shortcut color", "Remember page", "Display range",
            "Arrow keys", "Repeat delay", "Repeat strength", "Repeat policy", "Wrap around", "Navigation preset",
            "Window fade", "Smoothing", "Close with escape", "Update mode", "Keep on top", "State duration"}}}}},
    {"Style", {"Theme", "Glass", "Text"}, {{
        {Sheet::splitTall, false, {"Theme", "ACCENT", "LIGHT"}, {
            "Follow system theme", "High contrast", "Theme strength", "Theme mode", "Prefer dark", "Palette limit",
            "Theme key", "Tint controls", "Accent style", "Accent color", "Remember theme", "Tint range",
            "Animated light", "Light delay", "Light strength", "Light policy", "Pause when idle", "Light preset",
            "Theme fade", "Smoothing", "Cold reflections", "Update mode", "Rainbow edges", "Light duration"}},
        {Sheet::splitSplit, false, {"Glass", "FRAME", "REFRACTION", "BACKGROUND"}, {
            "Crystal glass", "Flat glass", "Glass thickness", "Glass mode", "Prefer clear", "Layer limit",
            "Preview key", "Bright edges", "Edge style", "Edge color", "Remember glass", "Edge range",
            "Refraction", "Refraction delay", "Refraction strength", "Refraction policy", "Double refraction", "Glass preset",
            "Blur fade", "Smoothing", "Grain", "Update mode", "Blur background", "State duration"}},
        {Sheet::tallSplit, false, {"Text", "OUTLINE", "SPACING"}, {
            "Smooth text", "Bold labels", "Text size", "Text mode", "Whole pixels", "Weight",
            "Preview key", "Show sample", "Text style", "Text color", "Remember text", "Display range",
            "Text outline", "Outline delay", "Outline opacity", "Outline policy", "Soft outline", "Outline preset",
            "Text fade", "Smoothing", "Tight spacing", "Update mode", "Even spacing", "State duration"}}}}},
}};
} // namespace content
} // namespace studio
