#pragma once

#include "GizmoControlStrategy.h"
#include "GizmoHandle.h"
#include "Math/Vector.h"
#include "Math/Matrix.h"

class UGizmoComponent;
struct RenderObject;

class GizmoTranslationControlStrategy : public IGizmoControlStrategy
{
public:
	GizmoTranslationControlStrategy(UGizmoComponent* controller);
	~GizmoTranslationControlStrategy() override;

public:
	virtual void CreateRenderObjects() override;

	virtual void Update() override;
	virtual void UpdateRenderObjects() override;

	virtual TArray<FGizmoHandle*> GetHandles() override { return Handles; }
	virtual FString GetGeometryName() override { return "GizmoTranslation"; }

	virtual void BeginDrag(const Ray& ray) override;
	virtual void UpdateDrag(const Ray& ray) override;
	virtual void EndDrag() override;

	virtual void SetDrawEnable(bool bEnable) override;

private:
	FGizmoHandle* GetCurrHandle() const;
	bool IsPlaneAxis(GizmoControllerAxis type) const;

private:
	UGizmoComponent* Controller;

	TArray<FMatrix> RelativeMatrices;

	FVector InitialObjectLocation;
	FVector InitialWorldPos;
	FVector InitialDragOffset;

	TArray<FGizmoHandle*> Handles;
};

