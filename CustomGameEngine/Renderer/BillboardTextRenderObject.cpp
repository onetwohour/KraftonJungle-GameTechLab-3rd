#include "BillboardTextRenderObject.h"
#include "Renderer/Material.h"
#include "Math/Matrix.h"
#include "Logger.h"
#include "EngineStatics.h"

void BillboardTextRenderObject::Initialize(
    ID3D11Device* InDevice,
    ID3D11DeviceContext* InDeviceContext,
    FMaterial* InMaterial,
    ID3D11ShaderResourceView* InAtlasSRV,
    ID3D11SamplerState* InSampler,
    UINT InitialVertexCapacity)
{
    Device = InDevice;
    DeviceContext = InDeviceContext;
    Material = InMaterial;
    AtlasSRV = InAtlasSRV;
    Sampler = InSampler;

    World = FMatrix::IdentityMatrix();
    bDepthEnabled = false;

    if (InitialVertexCapacity > 0)
    {
        EnsureVertexCapacity(InitialVertexCapacity);
    }
}

void BillboardTextRenderObject::EnsureVertexCapacity(UINT RequiredVertexCount)
{
    if (RequiredVertexCount <= VertexCapacity) return;
    if (!Device) return;

    VertexBuffer.Reset();

    D3D11_BUFFER_DESC desc = {};
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.ByteWidth = sizeof(FVertexFont) * RequiredVertexCount;
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HRESULT hr = Device->CreateBuffer(&desc, nullptr, VertexBuffer.GetAddressOf());
    if (FAILED(hr))
    {
        UE_LOG("BillboardTextRenderObject: failed to create vertex buffer 0x%08X\n", hr);
        return;
    }
    VertexCapacity = RequiredVertexCount;
}

void BillboardTextRenderObject::UpdateVertices(const TArray<FVertexFont>& InVertices)
{
    if (InVertices.empty())
    {
        VertexCount = 0;
        return;
    }

    EnsureVertexCapacity(static_cast<UINT>(InVertices.size()));

    if (!VertexBuffer || !DeviceContext) return;

    D3D11_MAPPED_SUBRESOURCE mapped = {};
    HRESULT hr = DeviceContext->Map(VertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if (FAILED(hr))
    {
        UE_LOG("BillboardTextRenderObject: failed to map vertex buffer 0x%08X\n", hr);
        return;
    }
    memcpy(mapped.pData, InVertices.data(), sizeof(FVertexFont) * InVertices.size());
    DeviceContext->Unmap(VertexBuffer.Get(), 0);

    VertexCount = static_cast<UINT>(InVertices.size());
}

void BillboardTextRenderObject::Render(ID3D11DeviceContext* Context)
{
    if (VertexCount == 0 || !Material || !VertexBuffer) return;

    Material->BindShaders(Context);

    UINT stride = sizeof(FVertexFont);
    UINT offset = 0;
    Context->IASetVertexBuffers(0, 1, VertexBuffer.GetAddressOf(), &stride, &offset);
    Context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    Context->PSSetShaderResources(0, 1, &AtlasSRV);
    Context->PSSetSamplers(0, 1, &Sampler);

    Context->Draw(VertexCount, 0);
    UEngineStatics::TotalDrawCalls++;
}
