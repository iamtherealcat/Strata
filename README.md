# Strata

![Strata in the Code Engine showcase](docs/preview.png)

A crystal glass menu with a rotating navigation wheel, beveled controls and moving highlights. Strata runs in its own window on Windows. The controls only change the local interface for the current session.

## Try it

- Scroll over the wheel to turn through eight sections. Use the three tabs along the top to switch panels.
- Select the sun or moon to change the theme. Pick a color or type a hex value to tint the glass.
- Drag a slider, open a list or select a key field. Escape clears a pending binding.
- Hold Ctrl and scroll to scale the menu from 70% to 150%.

![Strata interface at native size](docs/interface.png)

## Build on Windows

Install Visual Studio 2026 with **Desktop development with C++**, MSVC v145 and a Windows SDK. Open [Strata.sln](Strata.sln), choose **Release | x64** and press **Ctrl+F5**. The executable is written to `bin/x64/Release/Strata.exe`.

The C++20 project includes the Dear ImGui sources and embeds its fonts and graphics at build time. For a command-line build and offline checks, run `pwsh -NoProfile -File ./build.ps1 -Test` from the repository root.

## Source

[Window and input](src/app/main.cpp) · [Menu layout](src/ui/screen.cpp) · [Widgets](src/widgets/) · [DirectX 11 renderer](src/platform/dx11/) · [Resources](src/resources/assets.rc) · [Tests](tests/)

## Credits

An independent UI recreation by Code Engine. Based on [Lyapos Designer’s crystal glass showcase](https://www.youtube.com/watch?v=MGgFbAe_Be4). The glass artwork was reconstructed from the visual reference. The project includes [Dear ImGui](third_party/imgui/LICENSE.txt) and [Inter](assets/fonts/Inter-OFL.txt) with derived display fonts.
