#pragma once
#include "EngineTypes.h"
#include "TextTypes.h"
#include <d3d11.h>
#include "ImGui/imstb_truetype.h"

struct FDynamicFontAtlas
{
    bool Initialize(
        ID3D11Device* device,
		ID3D11DeviceContext* context,
        const wchar_t* ttfPath,
        float pixelHeight,
        int atlasWidth = 1024,
        int atlasHeight = 1024);

    bool EnsureGlyph(uint32 codepoint);
    void EnsureTextUTF8(const FString& text);

    const FGlyphMap& GetGlyphMap() const { return GlyphMap; }
    ID3D11ShaderResourceView* GetSRV() const { return AtlasSRV.Get(); }
    ID3D11SamplerState* GetSampler() const { return Sampler; }

    bool RasterizeGlyph(uint32 codepoint, FAtlasRegion& outRegion, TArray<uint8_t>& outBitmap, int& outW, int& outH);
    bool AllocateRect(int w, int h, int& outX, int& outY);
    void UploadRect(int x, int y, int w, int h);

	ID3D11DeviceContext* Context = nullptr;

    TComPtr<ID3D11Texture2D> AtlasTexture;
    TComPtr<ID3D11ShaderResourceView> AtlasSRV;
	ID3D11SamplerState* Sampler = nullptr; // Sampler는 여러 종류를 만들어 놓고 사용하기 때문에 포인터로 관리

    FGlyphMap GlyphMap;

    stbtt_fontinfo FontInfo = {};
    TArray<unsigned char> FontFileData;
    TArray<uint8_t> AtlasPixels;

    float Scale = 1.0f;
    int AtlasWidth = 1024;
    int AtlasHeight = 1024;
    bool bInitialized = false;

    int PenX = 1;
    int PenY = 1;
    int ShelfHeight = 0;
    int Padding = 1;
};