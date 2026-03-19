#include "BillboardTextBatch.h"
#include "Component/CameraComponent.h"

FBillboardTextBatch::FBillboardTextBatch() {}
FBillboardTextBatch::~FBillboardTextBatch() {}

void FBillboardTextBatch::Initialize(
    ID3D11Device* InDevice,
    ID3D11DeviceContext* InDeviceContext,
    FMaterial* InMaterial,
    ID3D11ShaderResourceView* InAtlasSRV,
    ID3D11SamplerState* InSampler,
    const FGlyphMap& InGlyphMap)
{
    Device = InDevice;
    DeviceContext = InDeviceContext;
    GlyphMap = InGlyphMap;

    RenderObj.Initialize(InDevice, InDeviceContext, InMaterial, InAtlasSRV, InSampler);
}

void FBillboardTextBatch::BeginFrame(UCameraComponent* InCamera)
{
    Camera = InCamera;
    Entries.clear();
}

void FBillboardTextBatch::Submit(const std::string& Text, const FVector& WorldPosition, const FColor& Color, float Height)
{
    FBillboardTextEntry entry;
    entry.Text = Text;
    entry.WorldPosition = WorldPosition;
    entry.Color = Color;
    entry.Height = Height;
    Entries.push_back(entry);
}

void FBillboardTextBatch::EndFrame()
{
    Vertices.clear();

    if (Camera && !Entries.empty())
    {
        BuildVertices();
    }

    RenderObj.UpdateVertices(Vertices);
}

void FBillboardTextBatch::BuildVertices()
{
    for (const FBillboardTextEntry& entry : Entries)
    {
        AppendText(entry);
    }
}

void FBillboardTextBatch::AppendText(const FBillboardTextEntry& Entry)
{
    if (GlyphMap.AtlasWidth == 0 || GlyphMap.AtlasHeight == 0) return;

    float glyphHeight = Entry.Height;

    // 전체 텍스트 너비 계산
    float totalWidth = 0.0f;
    for (char c : Entry.Text)
    {
        auto it = GlyphMap.Regions.find(c);
        if (it == GlyphMap.Regions.end()) continue;

        const FAtlasRegion& region = it->second;
        if (region.height > 0)
        {
            int advance = region.advance > 0 ? region.advance : region.width;
            totalWidth += glyphHeight * (float)advance / (float)region.height;
        }
    }

    // 중앙 정렬
    FVector cursor = Entry.WorldPosition;
    cursor = cursor - Camera->SideDirection * (totalWidth * 0.5f);

    for (char c : Entry.Text)
    {
        auto it = GlyphMap.Regions.find(c);
        if (it == GlyphMap.Regions.end())
        {
            // 알 수 없는 문자
            cursor = cursor + Camera->SideDirection * (glyphHeight * 0.5f);
            continue;
        }

        const FAtlasRegion& region = it->second;
        if (region.width <= 0 || region.height <= 0) continue;

        int advance = region.advance > 0 ? region.advance : region.width;
        float glyphWidth = glyphHeight * (float)advance / (float)region.height;

        float u0 = (float)region.x / (float)GlyphMap.AtlasWidth;
        float v0 = (float)region.y / (float)GlyphMap.AtlasHeight;
        float u1 = (float)(region.x + region.width) / (float)GlyphMap.AtlasWidth;
        float v1 = (float)(region.y + region.height) / (float)GlyphMap.AtlasHeight;

        FVector center = cursor + Camera->SideDirection * (glyphWidth * 0.5f);
        AppendGlyphQuad(center, glyphWidth, glyphHeight, u0, v0, u1, v1);

        cursor = cursor + Camera->SideDirection * glyphWidth;
    }
}

void FBillboardTextBatch::AppendGlyphQuad(
    const FVector& Center,
    float Width,
    float Height,
    float U0, float V0,
    float U1, float V1)
{
    FVector right = Camera->SideDirection;
    FVector up    = Camera->UpDirection;

    FVector p0 = Center - right * (Width * 0.5f) - up * (Height * 0.5f); // bottom-left
    FVector p1 = Center + right * (Width * 0.5f) - up * (Height * 0.5f); // bottom-right
    FVector p2 = Center + right * (Width * 0.5f) + up * (Height * 0.5f); // top-right
    FVector p3 = Center - right * (Width * 0.5f) + up * (Height * 0.5f); // top-left

    // triangle 1: p0, p1, p2
    Vertices.push_back({ p0.x, p0.y, p0.z, U0, V1 });
    Vertices.push_back({ p1.x, p1.y, p1.z, U1, V1 });
    Vertices.push_back({ p2.x, p2.y, p2.z, U1, V0 });

    // triangle 2: p0, p2, p3
    Vertices.push_back({ p0.x, p0.y, p0.z, U0, V1 });
    Vertices.push_back({ p2.x, p2.y, p2.z, U1, V0 });
    Vertices.push_back({ p3.x, p3.y, p3.z, U0, V0 });
}
