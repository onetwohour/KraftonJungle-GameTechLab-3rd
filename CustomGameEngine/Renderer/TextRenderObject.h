#pragma once

#include "Renderer/RenderObject.h"
#include "EngineTypes.h"
#include "TextTypes.h"
#include "VertexFont.h"
#include <d3d11.h>
#include "DynamicFontAtlas.h"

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
        FDynamicFontAtlas* InFontAtlas);

    void BuildFromEntries(
        const TArray<FTextEntry>& Entries,
        const FVector& Right,
        const FVector& Up);

    virtual bool Render(ID3D11DeviceContext* Context) override;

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

    TArray<FVertexFont> Vertices;
    TArray<uint32> Indices;
    TComPtr<ID3D11Buffer> DynamicVertexBuffer;
    TComPtr<ID3D11Buffer> DynamicIndexBuffer;
    UINT IndexCount = 0;
    UINT VertexCount = 0;
	FDynamicFontAtlas* FontAtlas = nullptr;
    
    static constexpr UINT MaxQuads = 16384;
    static constexpr UINT MaxVertices = MaxQuads * 4;
};
