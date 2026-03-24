#pragma once

#include "EngineTypes.h"
#include "PrimitiveComponent.h"
#include "TextTypes.h"

class UTextBatch : public UPrimitiveComponent
{
public:
    DECLARE_OBJECT(UTextBatch, UPrimitiveComponent)
    UTextBatch();
    ~UTextBatch();

    void Update(float deltaTime) override;
    void Submit(const FString& Text, const FColor& Color, float Height,
        FVector Position = FVector::Zero(),
        FRotator Rotation = FRotator(),
        FVector Scale = FVector::One());
    void Clear();

    virtual void CreateRenderObjects() override;
    virtual void UpdateRenderObjects() override;

private:
    TArray<FTextEntry> Entries;
    bool bEntriesDirty = true;
    bool bHasCachedCameraBasis = false;

    bool bPrevShowUUID = false;
    bool bPrevShowText = false;
    bool bWasShowingUUID = false;

public:
    bool bUseStaticAtlas = false;
};
