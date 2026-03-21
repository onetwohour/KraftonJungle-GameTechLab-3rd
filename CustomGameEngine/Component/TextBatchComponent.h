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

    void Submit(const FString& Text, const FColor& Color, float Height,
        FVector Position = FVector::Zero(),
        FRotator Rotation = FRotator(),
        FVector Scale = FVector::One());
    void Clear();
    void PrepareForRender();

    virtual void CreateRenderObjects() override;

private:
    virtual void UpdateRenderObjects() override;
    TArray<FTextEntry> Entries;
    bool bEntriesDirty = true;
    bool bHasCachedCameraBasis = false;
    FVector CachedCameraSide;
    FVector CachedCameraUp;
};
