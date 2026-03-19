#pragma once

#include "Renderer/RenderObject.h"
#include "VertexFont.h"
#include "EngineTypes.h"
#include <d3d11.h>

class BillboardTextRenderObject : public RenderObject
{
public:
    void Initialize(
        ID3D11Device* InDevice,
        ID3D11DeviceContext* InDeviceContext,
        FMaterial* InMaterial,
        ID3D11ShaderResourceView* InAtlasSRV,
        ID3D11SamplerState* InSampler,
        UINT InitialVertexCapacity = 4096);

    void UpdateVertices(const TArray<FVertexFont>& InVertices);

    virtual void Render(ID3D11DeviceContext* Context) override;

private:
    void EnsureVertexCapacity(UINT RequiredVertexCount);

    ID3D11Device* Device = nullptr;
    ID3D11DeviceContext* DeviceContext = nullptr;

    TComPtr<ID3D11Buffer> VertexBuffer;
    UINT VertexCount = 0;
    UINT VertexCapacity = 0;

    ID3D11ShaderResourceView* AtlasSRV = nullptr;
    ID3D11SamplerState* Sampler = nullptr;
};
