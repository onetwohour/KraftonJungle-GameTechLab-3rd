#pragma once
#include "PrimitiveComponent.h"

class UTextComponent : public UPrimitiveComponent
{
	DECLARE_OBJECT(UTextComponent, UPrimitiveComponent)
public:
	UTextComponent();
	virtual ~UTextComponent() override;

	void CreateRenderObjects() override {}
	void UpdateRenderObjects() override;

	void DrawProperties() override;

	const FString& GetText() const { return Text; }
	void SetText(const FString& InText) { Text = InText; MarkRenderStateDirty(); }

private:
	FString Text;
};

