#pragma once
#include "PrimitiveComponent.h"
#include "Renderer/SubUV.h"
#include <string>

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
	const wchar_t* GetTexturePath() const { return TexturePath.c_str(); }

	virtual void Update(float DeltaTime) override;
	void TickComponent(float DeltaTime);
	virtual RenderObject* CreateRenderObject() override;
private:
	std::wstring TexturePath;
	FSubUV SubUVData;
	int32 CurrentFrame = 0;
	float ElapsedTime = 0.0f;
};

