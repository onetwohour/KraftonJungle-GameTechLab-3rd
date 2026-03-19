cbuffer FrameConstant : register(b0)
{
    row_major matrix View;
    row_major matrix Projection;
};

cbuffer ObjectConstant : register(b1)
{
    row_major matrix Model;
    float4 Color;
    int bIsSelected;
    float3 Padding;
};

Texture2D FontAtlas : register(t0);
SamplerState FontSampler : register(s0);

struct VSInput
{
    float3 Position : POSITION;
    float2 TexCoord : TEXCOORD;
};

struct PSInput
{
    float4 Position : SV_POSITION;
    float2 TexCoord : TEXCOORD;
};

PSInput mainVS(VSInput input)
{
    PSInput output;
    matrix worldViewProj = mul(mul(Model, View), Projection);
    output.Position = mul(float4(input.Position, 1.0f), worldViewProj);
    output.TexCoord = input.TexCoord;
    return output;
}

float4 mainPS(PSInput input) : SV_TARGET
{
    float4 texColor = FontAtlas.Sample(FontSampler, input.TexCoord);
    float lum = dot(texColor.rgb, float3(0.299f, 0.587f, 0.114f));
    clip(lum - 0.05f);
    return float4(Color.rgb, lum * Color.a);
}
