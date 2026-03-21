#pragma once
#include "PrimitiveComponent.h"
#include "Renderer/SubUV.h"

class UParticleSubUVComp : public UPrimitiveComponent
{
	DECLARE_RTTI(UParticleSubUVComp, UPrimitiveComponent)
public:
	UParticleSubUVComp(const wchar_t* InTexture = nullptr);
	virtual ~UParticleSubUVComp() override;

	int32 Columns = 6;
	int32 Rows = 6;
	float PlayRate = 24.0f;

	void SetTexture(const wchar_t* path);

	virtual void Update(float DeltaTime) override;
	void TickComponent(float DeltaTime);
	virtual RenderObject* CreateRenderObject() override;
private:
	const wchar_t* TexturePath = nullptr;
	FSubUV SubUVData;
	int32 CurrentFrame = 0;
	float ElapsedTime = 0.0f;
};

