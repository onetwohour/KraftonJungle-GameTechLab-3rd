#pragma once

#include "EngineTypes.h"
#include "PrimitiveComponent.h"
#include "TextTypes.h"

class UTextBatch : public UPrimitiveComponent
{
public:
    DECLARE_RTTI(UTextBatch, UPrimitiveComponent)
    UTextBatch();
    ~UTextBatch();

    void SetGlyphMap(const FGlyphMap& InGlyphMap) { GlyphMap = InGlyphMap; }

    void Submit(const FString& Text, const FColor& Color, float Height,
        FVector Position = FVector::Zero(),
        FRotator Rotation = FRotator(),
        FVector Scale = FVector::One());
    void Clear();
    void PrepareForRender();

    virtual RenderObject* CreateRenderObject() override;

private:
    virtual void UpdateRenderObject() override;

    FGlyphMap GlyphMap;
    TArray<FTextEntry> Entries;
};
