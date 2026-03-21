#pragma once

#include "SceneComponent.h"
#include "Renderer/RenderObject.h"
#include "BoundingBox.h"

class URenderer;
struct FGeometry;

enum class EPrimitiveType
{
	Sphere,
	Cube,
	Triangle,
	Plane,
	ParticleSubUV,
	Axis,
	Text,
};

class UPrimitiveComponent : public USceneComponent
{
	DECLARE_RTTI(UPrimitiveComponent, USceneComponent)
public:
	UPrimitiveComponent();
	virtual ~UPrimitiveComponent() override;

	EPrimitiveType GetType();
	void SetType(EPrimitiveType);

	void SetRelativeLocation(const FVector& newLocation) override;
	void SetRelativeRotation(const FRotator& newRotation) override;
	void SetRelativeScale3D(const FVector& newScale) override;
	void SetRelativeQuaternion(FQuat newQuat) override;

	virtual void OnComponentAdded() override;
	virtual void Update(float DeltaTime);
	virtual RenderObject* CreateRenderObject();
	virtual RenderObject* GetRenderObject();
	void SetMaterial(int Handle) { MaterialHandle = Handle; }
	void MarkRenderStateDirty();
	bool GetRenderStateDirty();
	void ResolveRenderStateDirty();

	virtual json::JSON Serialize() override;
	virtual void Deserialize(json::JSON) override;

	FGeometry* GetGeometry() { return VResource; }

	FBoundingBox GetBoundingBox() { return WorldBoundingBox; }

	FString GetText() const { return Text; }
	void SetText(const FString& InText) { Text = InText; }

	bool Pickable = true;
private:
	virtual void UpdateRenderObject();

protected:
	FGeometry* VResource;
	EPrimitiveType type;
	RenderObject* RenderObj = nullptr;

	FString Text;
	
	FBoundingBox WorldBoundingBox;
	FBoundingBox LocalBoundingBox;

private:
	int MaterialHandle = -1;
};
