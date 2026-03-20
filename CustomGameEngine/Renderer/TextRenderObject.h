#pragma once

#include "Renderer/RenderObject.h"
#include "EngineTypes.h"
#include "TextTypes.h"
#include "VertexFont.h"
#include <d3d11.h>

struct FMaterial;

class TextRenderObject : public RenderObject
{
public:
    TextRenderObject();
    ~TextRenderObject();

    void Initialize(
        ID3D11Device* InDevice,
        ID3D11DeviceContext* InDeviceContext,
        FMaterial* InMaterial,
        ID3D11ShaderResourceView* InAtlasSRV,
        ID3D11SamplerState* InSampler,
        const FGlyphMap& InGlyphMap);

    void BuildFromEntries(
        const TArray<FTextEntry>& Entries,
        const FVector& Right,
        const FVector& Up);

    virtual void Render(ID3D11DeviceContext* Context) override;

private:
    void AppendText(const FTextEntry& Entry, const FVector& Right, const FVector& Up);
    void AppendGlyphQuad(
        const FVector& Center, float Width, float Height,
        float U0, float V0, float U1, float V1,
        const FVector& Right, const FVector& Up);
    void UploadVertices();

private:
    ID3D11Device* Device = nullptr;
    ID3D11DeviceContext* DeviceContext = nullptr;
    ID3D11ShaderResourceView* AtlasSRV = nullptr;
    ID3D11SamplerState* Sampler = nullptr;

    FGlyphMap GlyphMap;
    TArray<FVertexFont> Vertices;
    TComPtr<ID3D11Buffer> DynamicVertexBuffer;
    UINT VertexCount = 0;

    static constexpr UINT MaxVertices = 65536;
};
