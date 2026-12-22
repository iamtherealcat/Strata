// Icon outlines measured from the STRATA screen recording. Constexpr data only, no dependencies.
// Grid: 24 x 24, x right, y down, (12, 12) = icon centre. Pixel position = centre + (point - 12) * size / 24.
// Native size: 20 px in the wheel, 14 px in tab bar, day/night switch, check box and drop-down.
// width: stroke width in grid units, centred on the path (0 for filled shapes). Joins are round.
// round_caps: open ends are round when true, cut flat at the end point when false.
// Shapes of one icon overlap: take the union (maximum coverage), or draw with an opaque colour.
#pragma once
#include <cstddef>

namespace studio::icons {

struct Point { float x; float y; };

struct Shape {
    const Point* points;
    std::size_t count;
    float width;
    bool closed;
    bool filled;
    bool round_caps;
};

struct Icon {
    const Shape* shapes;
    std::size_t count;
};

inline constexpr float grid_size = 24.0f;
inline constexpr float wheel_size = 20.0f;
inline constexpr float small_size = 14.0f;
// The recording shows the crosshair with a slightly heavier stroke at 14 px and the pointer with a lighter one at 20 px.
inline constexpr float crosshair_small_width_scale = 1.12f;
inline constexpr float pointer_wheel_width_scale = 0.78f;

namespace detail {
inline constexpr Point crosshair_0[] = {
    {20.616f, 12.000f}, {20.583f, 12.751f}, {20.485f, 13.496f}, {20.322f, 14.230f}, {20.096f, 14.947f}, {19.809f, 15.641f},
    {19.462f, 16.308f}, {19.058f, 16.942f}, {18.600f, 17.538f}, {18.092f, 18.092f}, {17.538f, 18.600f}, {16.942f, 19.058f},
    {16.308f, 19.462f}, {15.641f, 19.809f}, {14.947f, 20.096f}, {14.230f, 20.322f}, {13.496f, 20.485f}, {12.751f, 20.583f},
    {12.000f, 20.616f}, {11.249f, 20.583f}, {10.504f, 20.485f}, {9.770f, 20.322f}, {9.053f, 20.096f}, {8.359f, 19.809f},
    {7.692f, 19.462f}, {7.058f, 19.058f}, {6.462f, 18.600f}, {5.908f, 18.092f}, {5.400f, 17.538f}, {4.942f, 16.942f},
    {4.538f, 16.308f}, {4.191f, 15.641f}, {3.904f, 14.947f}, {3.678f, 14.230f}, {3.515f, 13.496f}, {3.417f, 12.751f},
    {3.384f, 12.000f}, {3.417f, 11.249f}, {3.515f, 10.504f}, {3.678f, 9.770f}, {3.904f, 9.053f}, {4.191f, 8.359f},
    {4.538f, 7.692f}, {4.942f, 7.058f}, {5.400f, 6.462f}, {5.908f, 5.908f}, {6.462f, 5.400f}, {7.058f, 4.942f},
    {7.692f, 4.538f}, {8.359f, 4.191f}, {9.053f, 3.904f}, {9.770f, 3.678f}, {10.504f, 3.515f}, {11.249f, 3.417f},
    {12.000f, 3.384f}, {12.751f, 3.417f}, {13.496f, 3.515f}, {14.230f, 3.678f}, {14.947f, 3.904f}, {15.641f, 4.191f},
    {16.308f, 4.538f}, {16.942f, 4.942f}, {17.538f, 5.400f}, {18.092f, 5.908f}, {18.600f, 6.462f}, {19.058f, 7.058f},
    {19.462f, 7.692f}, {19.809f, 8.359f}, {20.096f, 9.053f}, {20.322f, 9.770f}, {20.485f, 10.504f}, {20.583f, 11.249f},
};
inline constexpr Point crosshair_1[] = {
    {17.580f, 12.000f}, {22.560f, 12.000f},
};
inline constexpr Point crosshair_2[] = {
    {12.000f, 17.580f}, {12.000f, 22.560f},
};
inline constexpr Point crosshair_3[] = {
    {6.420f, 12.000f}, {1.440f, 12.000f},
};
inline constexpr Point crosshair_4[] = {
    {12.000f, 6.420f}, {12.000f, 1.440f},
};
inline constexpr Point crosshair_5[] = {
    {11.988f, 12.000f}, {12.012f, 12.000f},
};
inline constexpr Shape crosshair_shapes[] = {
    {crosshair_0, 72, 2.04f, true, false, true},
    {crosshair_1, 2, 2.00f, false, false, false},
    {crosshair_2, 2, 2.00f, false, false, false},
    {crosshair_3, 2, 2.00f, false, false, false},
    {crosshair_4, 2, 2.00f, false, false, false},
    {crosshair_5, 2, 3.05f, false, false, true},
};

inline constexpr Point pointer_0[] = {
    {7.792f, 2.989f}, {7.827f, 2.891f}, {7.909f, 2.826f}, {8.012f, 2.814f}, {8.107f, 2.858f}, {18.522f, 11.931f},
    {18.558f, 11.973f}, {18.580f, 12.023f}, {18.587f, 12.078f}, {18.578f, 12.133f}, {18.554f, 12.182f}, {18.516f, 12.223f},
    {18.468f, 12.251f}, {18.414f, 12.264f}, {14.152f, 12.658f}, {14.115f, 12.671f}, {14.079f, 12.716f}, {14.080f, 12.774f},
    {16.716f, 19.722f}, {16.750f, 19.846f}, {16.757f, 19.974f}, {16.738f, 20.102f}, {16.694f, 20.223f}, {16.627f, 20.332f},
    {16.539f, 20.426f}, {16.433f, 20.500f}, {16.315f, 20.551f}, {14.683f, 21.069f}, {14.570f, 21.093f}, {14.455f, 21.097f},
    {14.341f, 21.080f}, {14.231f, 21.043f}, {14.131f, 20.986f}, {14.042f, 20.912f}, {13.968f, 20.823f}, {13.912f, 20.723f},
    {10.844f, 13.848f}, {10.805f, 13.807f}, {10.768f, 13.797f}, {10.714f, 13.815f}, {7.225f, 16.508f}, {7.178f, 16.535f},
    {7.071f, 16.544f}, {7.019f, 16.525f}, {6.943f, 16.450f}, {6.919f, 16.345f},
};
inline constexpr Shape pointer_shapes[] = {
    {pointer_0, 46, 2.33f, true, false, true},
};

inline constexpr Point funnel_0[] = {
    {3.617f, 2.897f}, {3.629f, 2.838f}, {3.662f, 2.788f}, {3.712f, 2.755f}, {3.771f, 2.743f}, {20.194f, 2.743f},
    {20.280f, 2.769f}, {20.323f, 2.811f}, {20.349f, 2.897f}, {20.349f, 5.835f}, {20.324f, 5.919f}, {13.980f, 12.504f},
    {13.948f, 12.553f}, {13.937f, 12.611f}, {13.937f, 20.770f}, {13.917f, 20.847f}, {13.861f, 20.903f}, {13.784f, 20.924f},
    {13.707f, 20.904f}, {10.107f, 18.867f}, {10.050f, 18.811f}, {10.029f, 18.733f}, {10.029f, 12.611f}, {10.017f, 12.553f},
    {9.985f, 12.504f}, {3.642f, 5.919f}, {3.617f, 5.835f},
};
inline constexpr Shape funnel_shapes[] = {
    {funnel_0, 27, 2.40f, true, false, true},
};

inline constexpr Point eye_0[] = {
    {21.888f, 12.000f}, {21.844f, 12.443f}, {21.713f, 12.993f}, {21.495f, 13.583f}, {21.194f, 14.193f}, {20.813f, 14.809f},
    {20.357f, 15.419f}, {19.830f, 16.015f}, {19.240f, 16.587f}, {18.593f, 17.129f}, {17.897f, 17.632f}, {17.161f, 18.091f},
    {16.396f, 18.501f}, {15.611f, 18.856f}, {14.819f, 19.152f}, {14.035f, 19.386f}, {13.276f, 19.555f}, {12.570f, 19.658f},
    {12.000f, 19.692f}, {11.430f, 19.658f}, {10.724f, 19.555f}, {9.965f, 19.386f}, {9.181f, 19.152f}, {8.389f, 18.856f},
    {7.604f, 18.501f}, {6.839f, 18.091f}, {6.103f, 17.632f}, {5.407f, 17.129f}, {4.760f, 16.587f}, {4.170f, 16.015f},
    {3.643f, 15.419f}, {3.187f, 14.809f}, {2.806f, 14.193f}, {2.505f, 13.583f}, {2.287f, 12.993f}, {2.156f, 12.443f},
    {2.112f, 12.000f}, {2.156f, 11.557f}, {2.287f, 11.007f}, {2.505f, 10.417f}, {2.806f, 9.807f}, {3.187f, 9.191f},
    {3.643f, 8.581f}, {4.170f, 7.985f}, {4.760f, 7.413f}, {5.407f, 6.871f}, {6.103f, 6.368f}, {6.839f, 5.909f},
    {7.604f, 5.499f}, {8.389f, 5.144f}, {9.181f, 4.848f}, {9.965f, 4.614f}, {10.724f, 4.445f}, {11.430f, 4.342f},
    {12.000f, 4.308f}, {12.570f, 4.342f}, {13.276f, 4.445f}, {14.035f, 4.614f}, {14.819f, 4.848f}, {15.611f, 5.144f},
    {16.396f, 5.499f}, {17.161f, 5.909f}, {17.897f, 6.368f}, {18.593f, 6.871f}, {19.240f, 7.413f}, {19.830f, 7.985f},
    {20.357f, 8.581f}, {20.813f, 9.191f}, {21.194f, 9.807f}, {21.495f, 10.417f}, {21.713f, 11.007f}, {21.844f, 11.557f},
};
inline constexpr Point eye_1[] = {
    {15.302f, 12.008f}, {15.287f, 12.288f}, {15.250f, 12.573f}, {15.188f, 12.854f}, {15.101f, 13.129f}, {14.991f, 13.395f},
    {14.858f, 13.650f}, {14.703f, 13.893f}, {14.528f, 14.121f}, {14.333f, 14.333f}, {14.121f, 14.528f}, {13.893f, 14.703f},
    {13.650f, 14.858f}, {13.395f, 14.991f}, {13.129f, 15.101f}, {12.854f, 15.188f}, {12.573f, 15.250f}, {12.288f, 15.287f},
    {12.000f, 15.300f}, {11.712f, 15.287f}, {11.427f, 15.250f}, {11.146f, 15.188f}, {10.871f, 15.101f}, {10.605f, 14.991f},
    {10.350f, 14.858f}, {10.107f, 14.703f}, {9.879f, 14.528f}, {9.667f, 14.333f}, {9.472f, 14.121f}, {9.297f, 13.893f},
    {9.142f, 13.650f}, {9.009f, 13.395f}, {8.899f, 13.129f}, {8.812f, 12.854f}, {8.750f, 12.573f}, {8.713f, 12.288f},
    {8.700f, 12.000f}, {8.713f, 11.712f}, {8.750f, 11.427f}, {8.812f, 11.146f}, {8.899f, 10.871f}, {9.009f, 10.605f},
    {9.142f, 10.350f}, {9.297f, 10.107f}, {9.472f, 9.879f}, {9.667f, 9.667f}, {9.879f, 9.472f}, {10.107f, 9.297f},
    {10.350f, 9.142f}, {10.605f, 9.009f}, {10.871f, 8.899f}, {11.146f, 8.812f}, {11.427f, 8.750f}, {11.712f, 8.713f},
    {11.821f, 8.655f}, {11.864f, 8.501f}, {11.803f, 8.730f}, {11.741f, 9.162f}, {11.885f, 10.235f}, {13.152f, 11.761f},
    {14.561f, 12.120f}, {15.163f, 12.045f}, {15.505f, 11.940f},
};
inline constexpr Shape eye_shapes[] = {
    {eye_0, 72, 2.16f, true, false, true},
    {eye_1, 63, 0.00f, true, true, true},
};

inline constexpr Point runner_0[] = {
    {16.848f, 4.380f}, {16.840f, 4.572f}, {16.814f, 4.763f}, {16.773f, 4.951f}, {16.715f, 5.135f}, {16.641f, 5.313f},
    {16.552f, 5.484f}, {16.449f, 5.646f}, {16.331f, 5.799f}, {16.201f, 5.941f}, {16.059f, 6.071f}, {15.906f, 6.189f},
    {15.744f, 6.292f}, {15.573f, 6.381f}, {15.395f, 6.455f}, {15.211f, 6.513f}, {15.023f, 6.554f}, {14.832f, 6.580f},
    {14.640f, 6.588f}, {14.448f, 6.580f}, {14.257f, 6.554f}, {14.069f, 6.513f}, {13.885f, 6.455f}, {13.707f, 6.381f},
    {13.536f, 6.292f}, {13.374f, 6.189f}, {13.221f, 6.071f}, {13.079f, 5.941f}, {12.949f, 5.799f}, {12.831f, 5.646f},
    {12.728f, 5.484f}, {12.639f, 5.313f}, {12.565f, 5.135f}, {12.507f, 4.951f}, {12.466f, 4.763f}, {12.440f, 4.572f},
    {12.432f, 4.380f}, {12.440f, 4.188f}, {12.466f, 3.997f}, {12.507f, 3.809f}, {12.565f, 3.625f}, {12.639f, 3.447f},
    {12.728f, 3.276f}, {12.831f, 3.114f}, {12.949f, 2.961f}, {13.079f, 2.819f}, {13.221f, 2.689f}, {13.374f, 2.571f},
    {13.536f, 2.468f}, {13.707f, 2.379f}, {13.885f, 2.305f}, {14.069f, 2.247f}, {14.257f, 2.206f}, {14.448f, 2.180f},
    {14.640f, 2.172f}, {14.832f, 2.180f}, {15.023f, 2.206f}, {15.211f, 2.247f}, {15.395f, 2.305f}, {15.573f, 2.379f},
    {15.744f, 2.468f}, {15.906f, 2.571f}, {16.059f, 2.689f}, {16.201f, 2.819f}, {16.331f, 2.961f}, {16.449f, 3.114f},
    {16.552f, 3.276f}, {16.641f, 3.447f}, {16.715f, 3.625f}, {16.773f, 3.809f}, {16.814f, 3.997f}, {16.840f, 4.188f},
};
inline constexpr Point runner_1[] = {
    {13.392f, 8.184f}, {11.940f, 12.888f},
};
inline constexpr Point runner_2[] = {
    {11.832f, 7.740f}, {8.316f, 8.640f}, {6.960f, 12.024f},
};
inline constexpr Point runner_3[] = {
    {14.580f, 9.228f}, {16.380f, 11.244f}, {19.128f, 10.416f},
};
inline constexpr Point runner_4[] = {
    {10.500f, 16.308f}, {8.616f, 18.516f}, {5.760f, 16.560f}, {4.920f, 16.680f},
};
inline constexpr Point runner_5[] = {
    {11.724f, 14.100f}, {15.300f, 17.256f}, {15.732f, 21.816f},
};
inline constexpr Point runner_6[] = {
    {15.732f, 21.816f}, {16.860f, 21.888f},
};
inline constexpr Shape runner_shapes[] = {
    {runner_0, 72, 2.16f, true, false, true},
    {runner_1, 2, 4.38f, false, false, true},
    {runner_2, 3, 2.16f, false, false, true},
    {runner_3, 3, 2.16f, false, false, true},
    {runner_4, 4, 2.16f, false, false, true},
    {runner_5, 3, 2.16f, false, false, true},
    {runner_6, 2, 2.16f, false, false, true},
};

inline constexpr Point sliders_0[] = {
    {2.400f, 5.616f}, {21.636f, 5.616f},
};
inline constexpr Point sliders_1[] = {
    {2.400f, 12.000f}, {21.636f, 12.000f},
};
inline constexpr Point sliders_2[] = {
    {2.400f, 18.612f}, {21.636f, 18.612f},
};
inline constexpr Point sliders_3[] = {
    {17.352f, 2.496f}, {17.352f, 8.736f},
};
inline constexpr Point sliders_4[] = {
    {6.492f, 8.880f}, {6.492f, 15.120f},
};
inline constexpr Point sliders_5[] = {
    {17.364f, 15.492f}, {17.364f, 21.732f},
};
inline constexpr Shape sliders_shapes[] = {
    {sliders_0, 2, 2.16f, false, false, false},
    {sliders_1, 2, 2.16f, false, false, false},
    {sliders_2, 2, 2.16f, false, false, false},
    {sliders_3, 2, 2.03f, false, false, false},
    {sliders_4, 2, 2.03f, false, false, false},
    {sliders_5, 2, 2.03f, false, false, false},
};

inline constexpr Point cards_0[] = {
    {4.416f, 6.081f}, {4.429f, 6.060f}, {4.453f, 6.061f}, {10.312f, 9.978f}, {10.456f, 10.087f}, {10.586f, 10.214f},
    {10.699f, 10.355f}, {10.794f, 10.509f}, {10.869f, 10.674f}, {10.924f, 10.846f}, {10.957f, 11.024f}, {10.968f, 11.205f},
    {10.968f, 22.311f}, {10.955f, 22.332f}, {10.931f, 22.331f}, {5.078f, 18.462f}, {4.933f, 18.352f}, {4.802f, 18.226f},
    {4.688f, 18.084f}, {4.592f, 17.929f}, {4.516f, 17.764f}, {4.461f, 17.591f}, {4.427f, 17.412f}, {4.416f, 17.230f},
};
inline constexpr Point cards_1[] = {
    {8.772f, 8.948f}, {8.772f, 3.909f}, {8.797f, 3.885f}, {14.668f, 7.806f}, {14.812f, 7.915f}, {14.942f, 8.042f},
    {15.055f, 8.183f}, {15.150f, 8.337f}, {15.225f, 8.502f}, {15.280f, 8.674f}, {15.313f, 8.852f}, {15.324f, 9.033f},
    {15.321f, 20.152f}, {15.287f, 20.159f}, {10.968f, 17.304f},
};
inline constexpr Point cards_2[] = {
    {13.128f, 6.776f}, {13.128f, 1.737f}, {13.153f, 1.713f}, {19.024f, 5.634f}, {19.168f, 5.743f}, {19.298f, 5.870f},
    {19.411f, 6.011f}, {19.506f, 6.165f}, {19.581f, 6.330f}, {19.636f, 6.502f}, {19.669f, 6.680f}, {19.680f, 6.861f},
    {19.677f, 17.980f}, {19.643f, 17.987f}, {15.324f, 15.132f},
};
inline constexpr Point cards_3[] = {
    {4.416f, 6.036f}, {4.567f, 6.442f},
};
inline constexpr Point cards_4[] = {
    {10.968f, 22.356f}, {11.119f, 22.762f},
};
inline constexpr Point cards_5[] = {
    {8.772f, 3.864f}, {8.923f, 4.270f},
};
inline constexpr Point cards_6[] = {
    {15.324f, 20.184f}, {15.475f, 20.590f},
};
inline constexpr Point cards_7[] = {
    {13.128f, 1.692f}, {13.279f, 2.098f},
};
inline constexpr Point cards_8[] = {
    {19.680f, 18.012f}, {19.831f, 18.418f},
};
inline constexpr Shape cards_shapes[] = {
    {cards_0, 24, 2.14f, true, false, true},
    {cards_1, 15, 2.14f, false, false, true},
    {cards_2, 15, 2.14f, false, false, true},
    {cards_3, 2, 1.28f, false, false, true},
    {cards_4, 2, 1.28f, false, false, true},
    {cards_5, 2, 1.28f, false, false, true},
    {cards_6, 2, 1.28f, false, false, true},
    {cards_7, 2, 1.28f, false, false, true},
    {cards_8, 2, 1.28f, false, false, true},
};

inline constexpr Point moon_0[] = {
    {14.280f, 3.017f}, {12.821f, 3.276f}, {11.739f, 3.512f}, {11.029f, 3.707f}, {10.677f, 3.819f}, {9.985f, 4.077f},
    {9.645f, 4.226f}, {9.309f, 4.389f}, {8.730f, 4.711f}, {8.169f, 5.078f}, {7.630f, 5.487f}, {7.116f, 5.935f},
    {6.630f, 6.417f}, {6.177f, 6.932f}, {5.760f, 7.476f}, {5.382f, 8.045f}, {5.049f, 8.637f}, {4.763f, 9.249f},
    {4.528f, 9.877f}, {4.347f, 10.519f}, {4.225f, 11.170f}, {4.166f, 11.829f}, {4.165f, 12.356f}, {4.203f, 12.883f},
    {4.280f, 13.409f}, {4.393f, 13.930f}, {4.541f, 14.444f}, {4.721f, 14.950f}, {4.931f, 15.445f}, {5.170f, 15.926f},
    {5.435f, 16.392f}, {5.726f, 16.841f}, {6.039f, 17.269f}, {6.373f, 17.675f}, {6.727f, 18.057f}, {7.097f, 18.411f},
    {7.784f, 18.966f}, {8.515f, 19.437f}, {9.286f, 19.833f}, {10.095f, 20.158f}, {10.936f, 20.420f}, {11.809f, 20.625f},
    {12.708f, 20.779f}, {13.631f, 20.888f}, {14.574f, 20.959f}, {15.534f, 20.999f}, {16.507f, 21.013f}, {17.491f, 21.008f},
    {19.474f, 20.966f}, {19.663f, 19.989f}, {19.068f, 19.983f}, {18.572f, 19.963f}, {18.274f, 19.937f}, {17.663f, 19.845f},
    {17.054f, 19.699f}, {16.453f, 19.503f}, {15.863f, 19.259f}, {15.288f, 18.969f}, {14.732f, 18.637f}, {14.200f, 18.264f},
    {13.695f, 17.854f}, {13.222f, 17.408f}, {12.784f, 16.930f}, {12.386f, 16.422f}, {12.031f, 15.886f}, {11.724f, 15.326f},
    {11.469f, 14.743f}, {11.265f, 14.129f}, {11.117f, 13.500f}, {11.024f, 12.858f}, {10.983f, 12.208f}, {10.992f, 11.554f},
    {11.051f, 10.900f}, {11.156f, 10.251f}, {11.307f, 9.610f}, {11.501f, 8.981f}, {11.737f, 8.370f}, {12.013f, 7.779f},
    {12.327f, 7.213f}, {12.678f, 6.675f}, {13.063f, 6.171f}, {13.263f, 5.938f}, {13.684f, 5.496f}, {14.130f, 5.082f},
    {14.835f, 4.503f}, {15.570f, 3.957f}, {16.320f, 3.429f},
};
inline constexpr Shape moon_shapes[] = {
    {moon_0, 87, 2.11f, true, false, true},
};

inline constexpr Point sun_0[] = {
    {15.891f, 11.829f}, {15.856f, 12.372f}, {15.749f, 12.907f}, {15.574f, 13.423f}, {15.333f, 13.911f}, {15.031f, 14.364f},
    {14.671f, 14.774f}, {14.262f, 15.133f}, {13.809f, 15.436f}, {13.320f, 15.677f}, {12.804f, 15.852f}, {12.269f, 15.959f},
    {11.726f, 15.994f}, {11.182f, 15.959f}, {10.648f, 15.852f}, {10.132f, 15.677f}, {9.643f, 15.436f}, {9.190f, 15.133f},
    {8.780f, 14.774f}, {8.421f, 14.364f}, {8.118f, 13.911f}, {7.877f, 13.423f}, {7.702f, 12.907f}, {7.596f, 12.372f},
    {7.560f, 11.829f}, {7.596f, 11.285f}, {7.702f, 10.750f}, {7.877f, 10.234f}, {8.118f, 9.746f}, {8.421f, 9.293f},
    {8.780f, 8.883f}, {9.190f, 8.524f}, {9.643f, 8.221f}, {10.132f, 7.980f}, {10.648f, 7.805f}, {11.182f, 7.698f},
    {11.726f, 7.663f}, {12.269f, 7.698f}, {12.804f, 7.805f}, {13.320f, 7.980f}, {13.809f, 8.221f}, {14.262f, 8.524f},
    {14.671f, 8.883f}, {15.031f, 9.293f}, {15.333f, 9.746f}, {15.574f, 10.234f}, {15.749f, 10.750f}, {15.856f, 11.285f},
};
inline constexpr Point sun_1[] = {
    {20.314f, 12.360f}, {22.886f, 12.360f},
};
inline constexpr Point sun_2[] = {
    {18.000f, 17.948f}, {19.636f, 19.585f},
};
inline constexpr Point sun_3[] = {
    {12.411f, 20.263f}, {12.411f, 22.834f},
};
inline constexpr Point sun_4[] = {
    {6.823f, 17.948f}, {5.187f, 19.585f},
};
inline constexpr Point sun_5[] = {
    {4.509f, 12.360f}, {1.937f, 12.360f},
};
inline constexpr Point sun_6[] = {
    {6.823f, 6.772f}, {5.187f, 5.135f},
};
inline constexpr Point sun_7[] = {
    {12.411f, 4.457f}, {12.411f, 1.886f},
};
inline constexpr Point sun_8[] = {
    {18.000f, 6.772f}, {19.636f, 5.135f},
};
inline constexpr Shape sun_shapes[] = {
    {sun_0, 48, 2.02f, true, false, true},
    {sun_1, 2, 1.97f, false, false, false},
    {sun_2, 2, 1.97f, false, false, false},
    {sun_3, 2, 1.97f, false, false, false},
    {sun_4, 2, 1.97f, false, false, false},
    {sun_5, 2, 1.97f, false, false, false},
    {sun_6, 2, 1.97f, false, false, false},
    {sun_7, 2, 1.97f, false, false, false},
    {sun_8, 2, 1.97f, false, false, false},
};

inline constexpr Point check_0[] = {
    {4.629f, 12.309f}, {9.394f, 17.074f}, {19.389f, 6.909f},
};
inline constexpr Shape check_shapes[] = {
    {check_0, 3, 3.63f, false, false, true},
};

inline constexpr Point chevron_down_0[] = {
    {5.657f, 8.846f}, {12.017f, 15.223f}, {18.326f, 8.743f},
};
inline constexpr Shape chevron_down_shapes[] = {
    {chevron_down_0, 3, 2.59f, false, false, true},
};

}  // namespace detail

inline constexpr Icon crosshair{detail::crosshair_shapes, 6};
inline constexpr Icon pointer{detail::pointer_shapes, 1};
inline constexpr Icon funnel{detail::funnel_shapes, 1};
inline constexpr Icon eye{detail::eye_shapes, 2};
inline constexpr Icon runner{detail::runner_shapes, 7};
inline constexpr Icon sliders{detail::sliders_shapes, 6};
inline constexpr Icon cards{detail::cards_shapes, 9};
inline constexpr Icon moon{detail::moon_shapes, 1};
inline constexpr Icon sun{detail::sun_shapes, 9};
inline constexpr Icon check{detail::check_shapes, 1};
inline constexpr Icon chevron_down{detail::chevron_down_shapes, 1};

}  // namespace studio::icons
