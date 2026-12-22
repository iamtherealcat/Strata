#pragma once
#include <d3d11.h>
#include <filesystem>
#include <span>
#include <wrl/client.h>
struct ImDrawList;
struct ImDrawCmd;

namespace studio::dx11 {
// Lights the glass sprites: own colour of the crystal + accent + drifting reflections, once per frame into one texture.
class Crystal {
  public:
    bool Load(ID3D11Device* device, std::span<const std::byte> day, std::span<const std::byte> night, std::span<const std::byte> shimmer);
    // angle of the travelling light, night 0 ... 1, accent as 0xAABBGGRR
    void Light(ID3D11DeviceContext* context, float angle, float night, unsigned accent);
    ID3D11ShaderResourceView* View() const { return lit.Get(); }
    // Draw callback, UserCallbackData = this
    static void Smooth(const ImDrawList* list, const ImDrawCmd* command);

  private:
    template <class T> using Ptr = Microsoft::WRL::ComPtr<T>;
    Ptr<ID3D11ShaderResourceView> source[3], lit;
    Ptr<ID3D11RenderTargetView> target;
    Ptr<ID3D11VertexShader> vertex;
    Ptr<ID3D11PixelShader> pixel;
    Ptr<ID3D11Buffer> constants;
    Ptr<ID3D11SamplerState> linear, smooth;
    Ptr<ID3D11RasterizerState> raster;
    Ptr<ID3D11DeviceContext> immediate;
    UINT width = 0, height = 0;
    float last[3] = {9, 9, 9};
};
// Straight RGBA picture from PNG bytes. COM has to be initialised on the calling thread.
bool Picture(ID3D11Device* device, std::span<const std::byte> png, ID3D11ShaderResourceView** view, UINT* width = nullptr, UINT* height = nullptr);
bool Picture(ID3D11Device* device, const std::filesystem::path& png, ID3D11ShaderResourceView** view);
} // namespace studio::dx11
