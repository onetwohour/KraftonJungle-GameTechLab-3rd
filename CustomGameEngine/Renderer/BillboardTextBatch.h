#pragma once

#include "Renderer/BillboardTextRenderObject.h"
#include "Math/Vector.h"
#include "EngineTypes.h"
#include <string>
#include <unordered_map>

class UCameraComponent;

struct FAtlasRegion
{
    int32 x = 0;
    int32 y = 0;
    int32 width = 0;
    int32 height = 0;
    int32 advance = 0;
};

struct FBillboardTextEntry
{
    std::string Text;
    FVector WorldPosition;
    FColor Color = FColor(1, 1, 1, 1);
    float Height = 0.35f;
};

struct FGlyphMap
{
    std::unordered_map<char, FAtlasRegion> Regions;
    int32 AtlasWidth = 0;
    int32 AtlasHeight = 0;
};

class FBillboardTextBatch
{
public:
    FBillboardTextBatch();
    ~FBillboardTextBatch();

    void Initialize(
        ID3D11Device* InDevice,
        ID3D11DeviceContext* InDeviceContext,
        FMaterial* InMaterial,
        ID3D11ShaderResourceView* InAtlasSRV,
        ID3D11SamplerState* InSampler,
        const FGlyphMap& InGlyphMap);

    void BeginFrame(UCameraComponent* InCamera);
    void Submit(const std::string& Text, const FVector& WorldPosition, const FColor& Color, float Height);
    void EndFrame();

    BillboardTextRenderObject* GetRenderObject() { return &RenderObj; }
    const BillboardTextRenderObject* GetRenderObject() const { return &RenderObj; }

    void SetGlyphMap(const FGlyphMap& InGlyphMap) { GlyphMap = InGlyphMap; }

private:
    void BuildVertices();
    void AppendText(const FBillboardTextEntry& Entry);
    void AppendGlyphQuad(
        const FVector& Center,
        float Width,
        float Height,
        float U0, float V0,
        float U1, float V1);

private:
    ID3D11Device* Device = nullptr;
    ID3D11DeviceContext* DeviceContext = nullptr;

    UCameraComponent* Camera = nullptr;
    FGlyphMap GlyphMap;

    TArray<FBillboardTextEntry> Entries;
    TArray<FVertexFont> Vertices;

    BillboardTextRenderObject RenderObj;
};