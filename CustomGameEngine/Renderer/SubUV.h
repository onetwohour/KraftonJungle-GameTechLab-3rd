#pragma once
#include "ConstantBuffer.h"
#include <d3d11.h>

struct FSubUV
{
    FConstantBuffer* CB = nullptr;
    TComPtr<ID3D11ShaderResourceView> SRV = nullptr;
    ID3D11SamplerState* Sampler = nullptr;
    int Columns = 1;
    int Rows = 1;
    int CurrentFrame = 0;

    void Bind(ID3D11DeviceContext* Context)
    {
        if (!CB || !SRV || !Sampler) throw;
        struct FSubUVConstant { float UVOffset[2]; float UVScale[2]; };
        float uScale = 1.0f / Columns;
        float vScale = 1.0f / Rows;
        FSubUVConstant data;
        data.UVOffset[0] = (CurrentFrame % Columns) * uScale;
        data.UVOffset[1] = (CurrentFrame / Columns) * vScale;
        data.UVScale[0] = uScale;
        data.UVScale[1] = vScale;
        CB->Update(Context, &data, sizeof(FSubUVConstant));
        ID3D11ShaderResourceView* RawSRV = SRV.Get();
        Context->PSSetShaderResources(0, 1, &RawSRV);
        Context->PSSetSamplers(0, 1, &Sampler);
    }
};