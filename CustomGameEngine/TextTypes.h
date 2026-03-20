#pragma once
#include "Math/Rotator.h"

struct FTextEntry
{
    FString Text;
    FVector Position;
	FVector Scale;
	FRotator Rotation;
    FColor Color = FColor(1, 1, 1, 1);
    float Height = 0.35f;
};

struct FAtlasRegion
{
    int32 x = 0;
    int32 y = 0;
    int32 width = 0;
    int32 height = 0;
    int32 advance = 0;
};

struct FGlyphMap
{
    TMap<char, FAtlasRegion> Regions;
    int32 AtlasWidth = 0;
    int32 AtlasHeight = 0;
};

static FGlyphMap BuildDefaultGlyphMap()
{
	// - 512x512 픽셀
	// - 16열 x 16행 = 256자, 셀 32x32
	// - CP437 문자셋, 인덱스 0부터 시작 (ASCII 32='space', 48='0', ...)
	const int atlasW = 512;
	const int atlasH = 512;
	const int cols = 16;
	const int rows = 16;
	const int cellW = atlasW / cols; // 32
	const int cellH = atlasH / rows; // 32
	const int numGlyphs = cols * rows;   // 256

	FGlyphMap glyphMap;
	glyphMap.AtlasWidth = atlasW;
	glyphMap.AtlasHeight = atlasH;

	for (int i = 0; i < numGlyphs; ++i)
	{
		char c = static_cast<char>(i);
		FAtlasRegion region;
		region.x = (i % cols) * cellW;
		region.y = (i / cols) * cellH;
		region.width = cellW;
		region.height = cellH;
		region.advance = cellW;
		glyphMap.Regions[c] = region;
	}

	return glyphMap;
}
