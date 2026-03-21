#include "TextRenderObject.h"
#include "Renderer/Material.h"
#include <algorithm>
#include <cmath>
#include <cstring>

TextRenderObject::TextRenderObject()
{
    PrimitiveTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    ShowFlag = EShowFlag::Debug;
}

TextRenderObject::~TextRenderObject()
{
}

void TextRenderObject::Initialize(
    ID3D11Device* InDevice,
    ID3D11DeviceContext* InDeviceContext,
    FMaterial* InMaterial,
    FDynamicFontAtlas* InFontAtlas)
{
    Device = InDevice;
    DeviceContext = InDeviceContext;
    Material = InMaterial;
	FontAtlas = InFontAtlas;
}

void TextRenderObject::BuildFromEntries(
    const TArray<FTextEntry>& Entries,
    const FVector& Right,
    const FVector& Up)
{
    Vertices.clear();
    Indices.clear();

    for (const FTextEntry& Entry : Entries)
    {
        FontAtlas->EnsureTextUTF8(Entry.Text);
        AppendText(Entry, Right, Up);

        if (Vertices.size() >= MaxVertices)
            break;
    }

    UploadVertices();
}

void TextRenderObject::AppendText(const FTextEntry& Entry, const FVector& Right, const FVector& Up)
{
    if (Entry.Text.empty() || !FontAtlas)
        return;

    const FGlyphMap& GlyphMap = FontAtlas->GetGlyphMap();
    const float FontLineHeightPx = GlyphMap.Ascent - GlyphMap.Descent;
    if (FontLineHeightPx <= 1e-6f)
        return;

    FMatrix EntryRotation = Entry.Rotation.ToMatrix();
    FVector LocalRight = EntryRotation.TransformVector(Right).Normalize();
    FVector LocalUp = EntryRotation.TransformVector(Up).Normalize();

    const float WidthScale = (std::abs(Entry.Scale.y) > 1e-6f) ? Entry.Scale.y : 1.0f;
    const float HeightScale = (std::abs(Entry.Scale.z) > 1e-6f) ? Entry.Scale.z : 1.0f;

    const float LineHeight = Entry.Height * HeightScale;

    const float PixelToWorldY = LineHeight / FontLineHeightPx;
    const float PixelToWorldX = PixelToWorldY * WidthScale;

    TArray<uint32> codepoints = DecodeUTF8(Entry.Text);

    TArray<float> TotalWidth = { 0.0f };
    for (uint32 cp : codepoints)
    {
        if (cp == '\n')
            TotalWidth.push_back(0.0f);

        auto It = GlyphMap.Regions.find(cp);
        if (It == GlyphMap.Regions.end())
        {
            TotalWidth[TotalWidth.size() - 1] += LineHeight * 0.5f;
            continue;
        }

        const FAtlasRegion& Region = It->second;
        TotalWidth[TotalWidth.size() - 1] += Region.advanceX * PixelToWorldX;
    }

    const FVector BaseOrigin = Entry.Position;

    float CursorX = 0.0f;
    float CursorY = 0.0f;
    uint32 LineNum = 0;

    for (uint32 cp : codepoints)
    {
        if (cp == '\n')
        {
            CursorX = 0.0f;
            CursorY += LineHeight;
            ++LineNum;
            continue;
        }

        auto It = GlyphMap.Regions.find(cp);
        if (It == GlyphMap.Regions.end())
        {
            CursorX += LineHeight * 0.5f;
            continue;
        }

        const FAtlasRegion& Region = It->second;

        const float Advance = Region.advanceX * PixelToWorldX;

        if (Region.width > 0 && Region.height > 0)
        {
            const float GlyphWidth = Region.width * PixelToWorldX;
            const float GlyphHeight = Region.height * PixelToWorldY;
            const float BearingX = Region.bearingX * PixelToWorldX;
            const float BearingY = Region.bearingY * PixelToWorldY;

            const float U0 = static_cast<float>(Region.x) / static_cast<float>(GlyphMap.AtlasWidth);
            const float V0 = static_cast<float>(Region.y) / static_cast<float>(GlyphMap.AtlasHeight);
            const float U1 = static_cast<float>(Region.x + Region.width) / static_cast<float>(GlyphMap.AtlasWidth);
            const float V1 = static_cast<float>(Region.y + Region.height) / static_cast<float>(GlyphMap.AtlasHeight);

            const FVector Center =
                BaseOrigin
                + LocalRight * (CursorX + BearingX + GlyphWidth * 0.5f)
                + LocalUp * (CursorY - BearingY - GlyphHeight * 0.5f)
                - LocalRight * (TotalWidth[LineNum] * 0.5f);;

            AppendGlyphQuad(Center, GlyphWidth, GlyphHeight, U0, V0, U1, V1, LocalRight, LocalUp);

            if (Vertices.size() + 4 > MaxVertices)
                return;
        }

        CursorX += Advance;
    }
}

void TextRenderObject::AppendGlyphQuad(
    const FVector& Center, float Width, float Height,
    float U0, float V0, float U1, float V1,
    const FVector& Right, const FVector& Up)
{
    if (Vertices.size() + 4 > MaxVertices)
        return;

    FVector HalfRight = Right * (Width * 0.5f);
    FVector HalfUp = Up * (Height * 0.5f);
    UINT base = Vertices.size();

    FVector P0 = Center - HalfRight - HalfUp; // bottom-left
    FVector P1 = Center + HalfRight - HalfUp; // bottom-right
    FVector P2 = Center + HalfRight + HalfUp; // top-right
    FVector P3 = Center - HalfRight + HalfUp; // top-left

    Vertices.emplace_back(P0.x, P0.y, P0.z, U0, V1);
    Vertices.emplace_back(P1.x, P1.y, P1.z, U1, V1);
    Vertices.emplace_back(P2.x, P2.y, P2.z, U1, V0);
    Vertices.emplace_back(P3.x, P3.y, P3.z, U0, V0);

    Indices.push_back(base + 0); Indices.push_back(base + 1); Indices.push_back(base + 2);
    Indices.push_back(base + 0); Indices.push_back(base + 2); Indices.push_back(base + 3);
}

void TextRenderObject::UploadVertices()
{
    VertexCount = static_cast<UINT>(Vertices.size());
    IndexCount = static_cast<UINT>(Indices.size());

    if (!Device || VertexCount == 0)
        return;

    if (!DynamicVertexBuffer)
    {
        D3D11_BUFFER_DESC Desc = {};
        Desc.Usage = D3D11_USAGE_DYNAMIC;
        Desc.ByteWidth = sizeof(FVertexFont) * MaxVertices;
        Desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        Device->CreateBuffer(&Desc, nullptr, DynamicVertexBuffer.GetAddressOf());
    }

    if (!DynamicIndexBuffer)
    {
        D3D11_BUFFER_DESC Desc = {};
        Desc.Usage = D3D11_USAGE_DYNAMIC;
        Desc.ByteWidth = sizeof(uint32) * MaxQuads * 6;
        Desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
        Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        Device->CreateBuffer(&Desc, nullptr, DynamicIndexBuffer.GetAddressOf());
    }

    D3D11_MAPPED_SUBRESOURCE Mapped = {};
    if (SUCCEEDED(DeviceContext->Map(DynamicVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &Mapped)))
    {
        std::memcpy(Mapped.pData, Vertices.data(), sizeof(FVertexFont) * VertexCount);
        DeviceContext->Unmap(DynamicVertexBuffer.Get(), 0);
    }

    Mapped = {};
    if (SUCCEEDED(DeviceContext->Map(DynamicIndexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &Mapped)))
    {
        std::memcpy(Mapped.pData, Indices.data(), sizeof(uint32) * IndexCount);
        DeviceContext->Unmap(DynamicIndexBuffer.Get(), 0);
    }
}

bool TextRenderObject::Render(ID3D11DeviceContext* Context)
{
    if (!Material || !DynamicVertexBuffer || VertexCount == 0)
        return false;

    Material->BindShaders(Context);

    UINT Stride = sizeof(FVertexFont);
    UINT Offset = 0;
    ID3D11Buffer* VB = DynamicVertexBuffer.Get();
    ID3D11Buffer* IB = DynamicIndexBuffer.Get();
    Context->IASetVertexBuffers(0, 1, &VB, &Stride, &Offset);
    Context->IASetIndexBuffer(IB, DXGI_FORMAT_R32_UINT, Offset);
    Context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    ID3D11ShaderResourceView* srv = FontAtlas->GetSRV();
    ID3D11SamplerState* sampler = FontAtlas->GetSampler();

    Context->PSSetShaderResources(0, 1, &srv);
    Context->PSSetSamplers(0, 1, &sampler);

    Context->DrawIndexed(IndexCount, 0, 0);

    return true;
}