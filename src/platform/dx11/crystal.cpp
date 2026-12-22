#include "crystal.hpp"
#include "../../resources/crystal/sprites.hpp"
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <d3dcompiler.h>
#include <fstream>
#include <vector>
#include <wincodec.h>

namespace studio::dx11 {
using Microsoft::WRL::ComPtr;
namespace {
constexpr char shader[] = R"(
Texture2D day : register(t0);
Texture2D night : register(t1);
Texture2D shimmer : register(t2);
SamplerState linearClamp : register(s0);
cbuffer Light : register(b0) {
    float4 accent;      // rgb, a = share of night
    float4 drift[2];    // cos and sin of p, 2p, 3p, 4p for the travelling light at angle p
    float4 size;        // height of one light picture in texels, its range in levels
    float4 even[2];     // sprites that fade evenly: the resting tabs
    float4 bar;         // filled part of a slider
    float4 thrown;      // light on the body: only its opacity counts
    float4 high[2];     // cos and sin of 5p ... 8p, used by that light alone
};
struct Vertex { float4 at : SV_Position; float2 uv : TEXCOORD0; };
Vertex vs(uint n : SV_VertexID) {
    Vertex v;
    v.uv = float2((n << 1) & 2, n & 2);
    v.at = float4(v.uv * float2(2, -2) + float2(-1, 1), 0, 1);
    return v;
}
// Sixteen pictures sit below each other in one texture: eight for day, eight for night.
float3 slice(float2 uv, int n) {
    float edge = .5 / size.x;
    float3 s = shimmer.SampleLevel(linearClamp, float2(uv.x, (clamp(uv.y, edge, 1 - edge) + n) / 16), 0).rgb;
    return (s * 255 - 128) / 127.5 * size.y / 255;
}
// The accent colours the glass in linear light: add = how much brighter it is under white than under black.
float3 toned(float3 own, float add, float keep) {
    float3 dark = pow(own * keep, 2.2), full = pow(saturate(own + add), 2.2);
    return pow(lerp(dark, full, pow(accent.rgb, 2.2)), 1 / 2.2);
}
float4 ps(Vertex v) : SV_Target {
    float4 a = day.SampleLevel(linearClamp, v.uv, 0), b = night.SampleLevel(linearClamp, v.uv, 0);
    bool inside = all(v.uv > bar.xy) && all(v.uv < bar.zw);
    float keep = inside ? 1 - .2 * max(accent.r, max(accent.g, accent.b)) : 1; // the lit line is purer in colour
    if (all(v.uv > thrown.xy) && all(v.uv < thrown.zw)) {
        float sum = a.a * 63.75;
        [unroll] for (int j = 0; j < 8; ++j) {
            float2 q = slice(v.uv, j).rg * 255;
            sum += drift[j / 4][j % 4] * q.r + high[j / 4][j % 4] * q.g;
        }
        return float4(1, 1, 1, saturate(sum / 255));
    }
    float gain = inside ? 1.06 : 1;
    float3 light = toned(a.rgb, b.a, keep) * gain, dark = toned(b.rgb, b.a, keep) * gain;
    [unroll] for (int n = 0; n < 8; ++n) {
        light += drift[n / 4][n % 4] * slice(v.uv, n);
        dark += drift[n / 4][n % 4] * slice(v.uv, n + 8);
    }
    // Glass is mixed close to linear light, so it stays bright for longer; the resting tabs are plain sheets.
    float curve = 1.8;
    [unroll] for (int k = 0; k < 2; ++k)
        if (all(v.uv > even[k].xy) && all(v.uv < even[k].zw))
            curve = 1;
    return float4(pow(lerp(pow(saturate(light), curve), pow(saturate(dark), curve), accent.a), 1 / curve), a.a);
}
)";
struct Constants { float accent[4], drift[8], size[4], place[4][4], high[8]; };
} // namespace

static bool Decode(IWICImagingFactory* factory, IWICBitmapDecoder* decoder, std::vector<BYTE>& pixels, UINT& width, UINT& height) {
    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICFormatConverter> converter;
    if (FAILED(decoder->GetFrame(0, &frame)) || FAILED(factory->CreateFormatConverter(&converter)) ||
        FAILED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) ||
        FAILED(converter->GetSize(&width, &height)))
        return false;
    pixels.resize(std::size_t(width) * height * 4);
    return SUCCEEDED(converter->CopyPixels(nullptr, width * 4, UINT(pixels.size()), pixels.data()));
}
bool Picture(ID3D11Device* device, std::span<const std::byte> png, ID3D11ShaderResourceView** view, UINT* outWidth, UINT* outHeight) {
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IWICStream> stream;
    ComPtr<IWICBitmapDecoder> decoder;
    std::vector<BYTE> pixels;
    UINT width = 0, height = 0;
    if (png.empty() || FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) ||
        FAILED(factory->CreateStream(&stream)) ||
        FAILED(stream->InitializeFromMemory(reinterpret_cast<BYTE*>(const_cast<std::byte*>(png.data())), DWORD(png.size()))) ||
        FAILED(factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnLoad, &decoder)) ||
        !Decode(factory.Get(), decoder.Get(), pixels, width, height))
        return false;
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    const D3D11_SUBRESOURCE_DATA data{pixels.data(), width * 4, 0};
    ComPtr<ID3D11Texture2D> texture;
    if (outWidth) *outWidth = width;
    if (outHeight) *outHeight = height;
    return SUCCEEDED(device->CreateTexture2D(&desc, &data, &texture)) && SUCCEEDED(device->CreateShaderResourceView(texture.Get(), nullptr, view));
}
bool Picture(ID3D11Device* device, const std::filesystem::path& png, ID3D11ShaderResourceView** view) {
    std::ifstream file(png, std::ios::binary);
    std::vector<char> bytes((std::istreambuf_iterator<char>(file)), {});
    return !bytes.empty() && Picture(device, std::as_bytes(std::span(bytes)), view);
}
bool Crystal::Load(ID3D11Device* device, std::span<const std::byte> day, std::span<const std::byte> night, std::span<const std::byte> shimmer) {
    last[0] = 9; // light the new texture in any case
    ComPtr<ID3DBlob> vs, ps;
    if (!Picture(device, day, &source[0], &width, &height) || !Picture(device, night, &source[1]) || !Picture(device, shimmer, &source[2]) ||
        FAILED(D3DCompile(shader, sizeof shader - 1, "crystal", nullptr, nullptr, "vs", "vs_4_0", 0, 0, &vs, nullptr)) ||
        FAILED(D3DCompile(shader, sizeof shader - 1, "crystal", nullptr, nullptr, "ps", "ps_4_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &ps, nullptr)) ||
        FAILED(device->CreateVertexShader(vs->GetBufferPointer(), vs->GetBufferSize(), nullptr, &vertex)) ||
        FAILED(device->CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(), nullptr, &pixel)))
        return false;
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 4;
    desc.ArraySize = desc.SampleDesc.Count = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
    desc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
    ComPtr<ID3D11Texture2D> texture;
    D3D11_RENDER_TARGET_VIEW_DESC top{};
    top.Format = desc.Format;
    top.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
    D3D11_BUFFER_DESC buffer{sizeof(Constants), D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
    D3D11_SAMPLER_DESC sampler{};
    sampler.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampler.AddressU = sampler.AddressV = sampler.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    sampler.MaxLOD = D3D11_FLOAT32_MAX;
    D3D11_RASTERIZER_DESC state{};
    state.FillMode = D3D11_FILL_SOLID;
    state.CullMode = D3D11_CULL_NONE;
    state.DepthClipEnable = TRUE;
    if (FAILED(device->CreateTexture2D(&desc, nullptr, &texture)) || FAILED(device->CreateShaderResourceView(texture.Get(), nullptr, &lit)) ||
        FAILED(device->CreateRenderTargetView(texture.Get(), &top, &target)) || FAILED(device->CreateBuffer(&buffer, nullptr, &constants)) ||
        FAILED(device->CreateSamplerState(&sampler, &linear)) || FAILED(device->CreateRasterizerState(&state, &raster)))
        return false;
    sampler.Filter = D3D11_FILTER_ANISOTROPIC;
    sampler.MaxAnisotropy = 4;
    sampler.MipLODBias = -.4f; // turned wheel segments stay crisp, straight sprites are not affected
    device->GetImmediateContext(&immediate);
    return SUCCEEDED(device->CreateSamplerState(&sampler, &smooth));
}
void Crystal::Light(ID3D11DeviceContext* context, float angle, float night, unsigned accent) {
    const float key[3] = {std::round(angle * 200), std::round(night * 1000), float(accent & 0xffffff)};
    if (!std::memcmp(key, last, sizeof key))
        return;
    std::memcpy(last, key, sizeof key);
    Constants c{};
    for (int n = 0; n < 3; ++n)
        c.accent[n] = float(accent >> 8 * n & 255) / 255;
    c.accent[3] = night;
    for (int n = 0; n < 4; ++n) {
        c.drift[2 * n] = std::cos((n + 1) * angle);
        c.drift[2 * n + 1] = std::sin((n + 1) * angle);
        c.high[2 * n] = std::cos((n + 5) * angle);
        c.high[2 * n + 1] = std::sin((n + 5) * angle);
    }
    c.size[0] = glass::atlasH;
    c.size[1] = glass::shimmerRange;
    int k = 0;
    for (const auto* t : {&glass::tab_off, &glass::tab_off2, &glass::track_on, &glass::thrown}) {
        const float edge[4] = {t->u / glass::atlasW, t->v / glass::atlasH, (t->u + t->w) / glass::atlasW, (t->v + t->h) / glass::atlasH};
        std::copy_n(edge, 4, c.place[k++]);
    }
    context->UpdateSubresource(constants.Get(), 0, nullptr, &c, 0, 0);

    // Keep what the host has bound; this runs inside a foreign frame as well.
    ID3D11RenderTargetView* oldTargets[D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT]{};
    ComPtr<ID3D11HullShader> oldHull;
    ComPtr<ID3D11DomainShader> oldDomain;
    ComPtr<ID3D11DepthStencilView> oldDepth;
    ComPtr<ID3D11RasterizerState> oldRaster;
    ComPtr<ID3D11BlendState> oldBlend;
    ComPtr<ID3D11InputLayout> oldLayout;
    ComPtr<ID3D11VertexShader> oldVertex;
    ComPtr<ID3D11PixelShader> oldPixel;
    ComPtr<ID3D11GeometryShader> oldGeometry;
    ComPtr<ID3D11SamplerState> oldSampler;
    ComPtr<ID3D11Buffer> oldConstants;
    ID3D11ShaderResourceView* oldViews[3]{};
    D3D11_PRIMITIVE_TOPOLOGY oldTopology;
    D3D11_VIEWPORT oldPort[D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE];
    UINT ports = D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE, oldMask;
    float oldFactor[4];
    context->OMGetRenderTargets(D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT, oldTargets, &oldDepth);
    context->HSGetShader(&oldHull, nullptr, nullptr);
    context->DSGetShader(&oldDomain, nullptr, nullptr);
    context->OMGetBlendState(&oldBlend, oldFactor, &oldMask);
    context->RSGetState(&oldRaster);
    context->RSGetViewports(&ports, oldPort);
    context->IAGetInputLayout(&oldLayout);
    context->IAGetPrimitiveTopology(&oldTopology);
    context->VSGetShader(&oldVertex, nullptr, nullptr);
    context->PSGetShader(&oldPixel, nullptr, nullptr);
    context->GSGetShader(&oldGeometry, nullptr, nullptr);
    context->PSGetSamplers(0, 1, &oldSampler);
    context->PSGetConstantBuffers(0, 1, &oldConstants);
    context->PSGetShaderResources(0, 3, oldViews);

    ID3D11ShaderResourceView* views[3] = {source[0].Get(), source[1].Get(), source[2].Get()};
    ID3D11ShaderResourceView* none[3]{};
    const D3D11_VIEWPORT port{0, 0, float(width), float(height), 0, 1};
    context->PSSetShaderResources(0, 3, none);
    context->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
    context->OMSetBlendState(nullptr, nullptr, 0xffffffff);
    context->RSSetState(raster.Get());
    context->RSSetViewports(1, &port);
    context->IASetInputLayout(nullptr);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(vertex.Get(), nullptr, 0);
    context->HSSetShader(nullptr, nullptr, 0);
    context->DSSetShader(nullptr, nullptr, 0);
    context->GSSetShader(nullptr, nullptr, 0);
    context->PSSetShader(pixel.Get(), nullptr, 0);
    context->PSSetSamplers(0, 1, linear.GetAddressOf());
    context->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
    context->PSSetShaderResources(0, 3, views);
    context->Draw(3, 0);
    context->PSSetShaderResources(0, 3, none);
    context->OMSetRenderTargets(0, nullptr, nullptr);
    context->GenerateMips(lit.Get());

    context->OMSetRenderTargets(D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT, oldTargets, oldDepth.Get());
    for (auto* view : oldTargets)
        if (view)
            view->Release();
    context->HSSetShader(oldHull.Get(), nullptr, 0);
    context->DSSetShader(oldDomain.Get(), nullptr, 0);
    context->OMSetBlendState(oldBlend.Get(), oldFactor, oldMask);
    context->RSSetState(oldRaster.Get());
    context->RSSetViewports(ports, oldPort);
    context->IASetInputLayout(oldLayout.Get());
    context->IASetPrimitiveTopology(oldTopology);
    context->VSSetShader(oldVertex.Get(), nullptr, 0);
    context->PSSetShader(oldPixel.Get(), nullptr, 0);
    context->GSSetShader(oldGeometry.Get(), nullptr, 0);
    context->PSSetSamplers(0, 1, oldSampler.GetAddressOf());
    context->PSSetConstantBuffers(0, 1, oldConstants.GetAddressOf());
    context->PSSetShaderResources(0, 3, oldViews);
    for (auto* view : oldViews)
        if (view)
            view->Release();
}
void Crystal::Smooth(const ImDrawList*, const ImDrawCmd* command) {
    const auto* self = static_cast<const Crystal*>(command->UserCallbackData);
    const auto* state = static_cast<ImGui_ImplDX11_RenderState*>(ImGui::GetPlatformIO().Renderer_RenderState);
    (state ? state->DeviceContext : self->immediate.Get())->PSSetSamplers(0, 1, self->smooth.GetAddressOf());
}
} // namespace studio::dx11
