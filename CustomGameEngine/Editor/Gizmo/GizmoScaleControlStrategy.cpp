#include "GizmoScaleControlStrategy.h"
#include "Component/GizmoComponent.h"
#include "ResourceManager.h"
#include "Object.h"
#include "Renderer/Renderer.h"
#include "Renderer/RenderObject.h"
#include "Component/SceneComponent.h"
#include "Editor/Picker.h"
#include "Logger.h"

GizmoScaleControlStrategy::GizmoScaleControlStrategy(UGizmoComponent* controller)
{
	Controller = controller;
}

GizmoScaleControlStrategy::~GizmoScaleControlStrategy()
{
	SetDrawEnable(false);
	for (FGizmoHandle* handle : Handles)
	{
		delete handle;
	}
}

void GizmoScaleControlStrategy::CreateRenderObjects()
{
	ResourceManager* resourceManager = ResourceManager::GetInstance();

	Handles.resize(7);

	// X-Axis
	Handles[0] = new FGizmoHandle();
	Handles[0]->AxisDirection = FVector::Forward();
	Handles[0]->PlaneNormal = FVector::Up();
	Handles[0]->AxisType = GizmoControllerAxis::X;
	Handles[0]->Color = FColor::Red();
	Handles[0]->RenderObj = new RenderObject();
	Handles[0]->RenderObj->Geometry = &resourceManager->GetGeometry("GizmoScale");
	Handles[0]->RenderObj->Material = &resourceManager->GetMaterial(L"Shader/ShaderW0.hlsl");
	Handles[0]->RenderObj->bDepthEnabled = false;
	Handles[0]->RenderObj->Color = FColor(1.0f, 0.0f, 0.0f, 1.0f);
	Handles[0]->RenderObj->ShowFlag = EShowFlag::Gizmo;
	Handles[0]->LocalMatrix = FMatrix::RotationYMatrix(90.0f) * FMatrix::TranslationMatrix(0.5f, 0.0f, 0.0f);

	// Y-Axis
	Handles[1] = new FGizmoHandle();
	Handles[1]->AxisDirection = FVector::Right();
	Handles[1]->PlaneNormal = FVector::Up();
	Handles[1]->AxisType = GizmoControllerAxis::Y;
	Handles[1]->Color = FColor::Green();
	Handles[1]->RenderObj = new RenderObject();
	Handles[1]->RenderObj->Geometry = &resourceManager->GetGeometry("GizmoScale");
	Handles[1]->RenderObj->Material = &resourceManager->GetMaterial(L"Shader/ShaderW0.hlsl");
	Handles[1]->RenderObj->bDepthEnabled = false;
	Handles[1]->RenderObj->Color = FColor(0.0f, 1.0f, 0.0f, 1.0f);
	Handles[1]->RenderObj->ShowFlag = EShowFlag::Gizmo;
	Handles[1]->LocalMatrix = FMatrix::RotationXMatrix(-90.0f) * FMatrix::TranslationMatrix(0.0f, 0.5f, 0.0f);

	// Z-Axis
	Handles[2] = new FGizmoHandle();
	Handles[2]->AxisDirection = FVector::Up();
	Handles[2]->PlaneNormal = FVector::Right();
	Handles[2]->AxisType = GizmoControllerAxis::Z;
	Handles[2]->Color = FColor::Blue();
	Handles[2]->RenderObj = new RenderObject();
	Handles[2]->RenderObj->Geometry = &resourceManager->GetGeometry("GizmoScale");
	Handles[2]->RenderObj->Material = &resourceManager->GetMaterial(L"Shader/ShaderW0.hlsl");
	Handles[2]->RenderObj->bDepthEnabled = false;
	Handles[2]->RenderObj->Color = FColor(0.0f, 0.0f, 1.0f, 1.0f);
	Handles[2]->RenderObj->ShowFlag = EShowFlag::Gizmo;
	Handles[2]->LocalMatrix = FMatrix::TranslationMatrix(0.0f, 0.0f, 0.5f);

	// XY-Axis
	Handles[3] = new FGizmoHandle();
	Handles[3]->AxisDirection = FVector(1.0f, 1.0f, 0.0f).Normalize();
	Handles[3]->PlaneNormal = FVector::Up();
	Handles[3]->AxisType = GizmoControllerAxis::XY;
	Handles[3]->Color = FColor(1.0f, 1.0f, 1.0f, 1.0f);
	Handles[3]->RenderObj = new RenderObject();
	Handles[3]->RenderObj->Geometry = &resourceManager->GetGeometry("GizmoScaleLine");
	Handles[3]->RenderObj->Material = &resourceManager->GetMaterial(L"Shader/ShaderW0.hlsl");
	Handles[3]->RenderObj->bDepthEnabled = false;
	Handles[3]->RenderObj->Color = FColor(1.0f, 1.0f, 1.0f, 1.0f);
	Handles[3]->RenderObj->ShowFlag = EShowFlag::Gizmo;
	Handles[3]->LocalMatrix = FMatrix::EulerRotationMatrix(-90.0f, 0.0f, 0.0f);

	// XZ-Axis
	Handles[4] = new FGizmoHandle();
	Handles[4]->AxisDirection = FVector(1.0f, 0.0f, 1.0f).Normalize();
	Handles[4]->PlaneNormal = FVector::Right();
	Handles[4]->AxisType = GizmoControllerAxis::XZ;
	Handles[4]->Color = FColor(1.0f, 0.0f, 1.0f, 1.0f);
	Handles[4]->RenderObj = new RenderObject();
	Handles[4]->RenderObj->Geometry = &resourceManager->GetGeometry("GizmoScaleLine");
	Handles[4]->RenderObj->Material = &resourceManager->GetMaterial(L"Shader/ShaderW0.hlsl");
	Handles[4]->RenderObj->bDepthEnabled = false;
	Handles[4]->RenderObj->Color = FColor(1.0f, 0.0f, 1.0f, 1.0f);
	Handles[4]->RenderObj->ShowFlag = EShowFlag::Gizmo;
	Handles[4]->LocalMatrix = FMatrix::IdentityMatrix();

	// YZ-Axis
	Handles[5] = new FGizmoHandle();
	Handles[5]->AxisDirection = FVector(0.0f, 1.0f, 1.0f).Normalize();
	Handles[5]->PlaneNormal = FVector::Forward();
	Handles[5]->AxisType = GizmoControllerAxis::YZ;
	Handles[5]->Color = FColor(0.0f, 1.0f, 1.0f, 1.0f);
	Handles[5]->RenderObj = new RenderObject();
	Handles[5]->RenderObj->Geometry = &resourceManager->GetGeometry("GizmoScaleLine");
	Handles[5]->RenderObj->Material = &resourceManager->GetMaterial(L"Shader/ShaderW0.hlsl");
	Handles[5]->RenderObj->bDepthEnabled = false;
	Handles[5]->RenderObj->Color = FColor(0.0f, 1.0f, 1.0f, 1.0f);
	Handles[5]->RenderObj->ShowFlag = EShowFlag::Gizmo;
	Handles[5]->LocalMatrix = FMatrix::RotationZMatrix(90.0f);

	// XYZ-Axis
	Handles[6] = new FGizmoHandle();
	Handles[6]->AxisDirection = FVector(1.0f, 1.0f, 1.0f).Normalize();
	Handles[6]->PlaneNormal = FVector::Zero();
	Handles[6]->AxisType = GizmoControllerAxis::XYZ;
	Handles[6]->Color = FColor(1.0f, 1.0f, 1.0f, 1.0f);
	Handles[6]->RenderObj = new RenderObject();
	Handles[6]->RenderObj->Geometry = &resourceManager->GetGeometry("GizmoScaleBox");
	Handles[6]->RenderObj->Material = &resourceManager->GetMaterial(L"Shader/ShaderW0.hlsl");
	Handles[6]->RenderObj->bDepthEnabled = false;
	Handles[6]->RenderObj->Color = FColor(1.0f, 1.0f, 1.0f, 1.0f);
	Handles[6]->RenderObj->ShowFlag = EShowFlag::Gizmo;
	Handles[6]->LocalMatrix = FMatrix::IdentityMatrix();

	FLevel::GetInstance().RegisterRenderObject(Handles[0]->RenderObj);
	FLevel::GetInstance().RegisterRenderObject(Handles[1]->RenderObj);
	FLevel::GetInstance().RegisterRenderObject(Handles[2]->RenderObj);
	FLevel::GetInstance().RegisterRenderObject(Handles[3]->RenderObj);
	FLevel::GetInstance().RegisterRenderObject(Handles[4]->RenderObj);
	FLevel::GetInstance().RegisterRenderObject(Handles[5]->RenderObj);
	FLevel::GetInstance().RegisterRenderObject(Handles[6]->RenderObj);
}

void GizmoScaleControlStrategy::Update()
{
}

void GizmoScaleControlStrategy::UpdateRenderObjects()
{
	for (size_t i = 0; i < Handles.size(); i++)
	{
		Handles[i]->RenderObj->World = Handles[i]->LocalMatrix * Controller->GetRelativeMatrix();
		Handles[i]->RenderObj->Color = (Controller->HoverAxis == static_cast<GizmoControllerAxis>(i + 1)) ? FColor::Yellow() : Handles[i]->Color;
	}
}

void GizmoScaleControlStrategy::BeginDrag(const Ray& ray)
{
	InitialObjectScale = Controller->GetAttachedComponent()->GetRelativeScale3D();

	FGizmoHandle* currHandle = GetCurrHandle();
	if (!currHandle) return;

	FVector axisDir = Controller->GetRelativeMatrix().TransformVector(currHandle->AxisDirection).Normalize();
	FVector worldOrigin = Controller->GetRelativeMatrix().TransformPoint(FVector::Zero());

	if (currHandle->AxisType == GizmoControllerAxis::XYZ)
	{
		float t;
		if (ray.IntersectsPlane(worldOrigin, Controller->GetRelativeMatrix().TransformVector(FVector::Up()), t))
		{
			FVector hitPoint = ray.Origin + ray.Direction * t;
			InitialDragOffset = hitPoint;
		}
	}
	else
	{
		InitialWorldPos = worldOrigin;
		InitialDragOffset.x = Controller->GetClosestPointOnAxis(ray, worldOrigin, axisDir);
	}
}

void GizmoScaleControlStrategy::UpdateDrag(const Ray& ray)
{
	FGizmoHandle* currHandle = GetCurrHandle();
	if (!currHandle) return;

	FVector axisDir = Controller->GetRelativeMatrix().TransformVector(currHandle->AxisDirection).Normalize();
	FVector worldOrigin = Controller->GetRelativeMatrix().TransformPoint(FVector::Zero());

	float currentT;
	float deltaT;
	if (currHandle->AxisType == GizmoControllerAxis::XYZ)
	{
		FVector worldOrigin = Controller->GetRelativeMatrix().TransformPoint(FVector(0, 0, 0));
		float t;
		if (ray.IntersectsPlane(worldOrigin, Controller->GetRelativeMatrix().TransformVector(FVector::Up()).Normalize(), t))
		{
			FVector hitPoint = ray.Origin + ray.Direction * t;
			FVector delta = hitPoint - InitialDragOffset;
			deltaT = delta.Length();
		}
	}
	else
	{
		currentT = Controller->GetClosestPointOnAxis(ray, InitialWorldPos, axisDir);
		deltaT = currentT - InitialDragOffset.x;
	}

	FVector newScale = InitialObjectScale;

	switch (Controller->CurrentAxis)
	{
	case GizmoControllerAxis::X:
		newScale.x += deltaT;
		break;
	case GizmoControllerAxis::Y:
		newScale.y += deltaT;
		break;
	case GizmoControllerAxis::Z:
		newScale.z += deltaT;
		break;
	case GizmoControllerAxis::XY:
		newScale.x += deltaT;
		newScale.y += deltaT;
		break;
	case GizmoControllerAxis::XZ:
		newScale.x += deltaT;
		newScale.z += deltaT;
		break;
	case GizmoControllerAxis::YZ:
		newScale.y += deltaT;
		newScale.z += deltaT;
		break;
	case GizmoControllerAxis::XYZ:
		newScale.x += deltaT;
		newScale.y += deltaT;
		newScale.z += deltaT;
		break;
	}
	
	Controller->GetAttachedComponent()->SetRelativeScale3D(newScale);
}

void GizmoScaleControlStrategy::EndDrag()
{
}

void GizmoScaleControlStrategy::SetDrawEnable(bool bEnable)
{
	for (FGizmoHandle* handle : Handles)
	{
		handle->RenderObj->bIsVisible = bEnable;
	}
}

FGizmoHandle* GizmoScaleControlStrategy::GetCurrHandle() const
{
	for (FGizmoHandle* handle : Handles)
	{
		if (handle->AxisType == Controller->CurrentAxis)
		{
			return handle;
		}
	}
	return nullptr;
}
