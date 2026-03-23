#include "GizmoRotationControlStrategy.h"
#include "Component/GizmoComponent.h"
#include "ResourceManager.h"
#include "Object.h"
#include "Renderer/Renderer.h"
#include "Renderer/RenderObject.h"
#include "Component/SceneComponent.h"
#include "Logger.h"

GizmoRotationControlStrategy::GizmoRotationControlStrategy(UGizmoComponent* controller)
{
	Controller = controller;
}

GizmoRotationControlStrategy::~GizmoRotationControlStrategy()
{
	SetDrawEnable(false);
	for (FGizmoHandle* handle : Handles)
	{
		delete handle;
	}
}

static FGizmoHandle* CreateHandle(FVector axisDirection, FVector planeNormal, GizmoControllerAxis axisType, FColor color, const FString& geometryName, const FMatrix& localMatrix)
{
	ResourceManager* resourceManager = ResourceManager::GetInstance();
	FGizmoHandle* handle = new FGizmoHandle();
	handle->AxisDirection = axisDirection;
	handle->PlaneNormal = planeNormal;
	handle->AxisType = axisType;
	handle->Color = color;
	handle->RenderObj = new RenderObject();
	handle->RenderObj->Geometry = &resourceManager->GetGeometry(geometryName);
	handle->RenderObj->Material = &resourceManager->GetMaterial(L"Shader/ShaderW0.hlsl");
	handle->RenderObj->bDepthEnabled = false;
	handle->RenderObj->bIsVisible = false;
	handle->RenderObj->Color = color;
	handle->RenderObj->ShowFlag = EShowFlag::Gizmo;
	handle->LocalMatrix = localMatrix;
	return handle;
}

void GizmoRotationControlStrategy::CreateRenderObjects()
{
	ResourceManager* resourceManager = ResourceManager::GetInstance();

	Handles.resize(3);

	Handles[0] = CreateHandle(FVector::Forward(), FVector::Up(), GizmoControllerAxis::X, FColor::Red(), "GizmoRotation", FMatrix::IdentityMatrix());
	Handles[1] = CreateHandle(FVector::Right(), FVector::Up(), GizmoControllerAxis::Y, FColor::Green(), "GizmoRotation", FMatrix::EulerRotationMatrix(0.0f, 0.0f, -90.0f));
	Handles[2] = CreateHandle(FVector::Up(), FVector::Right(), GizmoControllerAxis::Z, FColor::Blue(), "GizmoRotation", FMatrix::EulerRotationMatrix(0.0f, 90.0f, 0.0f));

	for (size_t i = 0; i < Handles.size(); i++)
	{
		FLevel::GetInstance().RegisterRenderObject(Handles[i]->RenderObj);
	}
}

void GizmoRotationControlStrategy::Update()
{
	const FVector Origin = Controller->GetRelativeLocation();
	const FVector OScale = Controller->GetAttachedComponent()->GetRelativeScale3D();
	auto MakeTransform = [](const FVector& Origin, const FVector& U, const FVector& V, const FVector& N, const FVector& Scale) -> FMatrix
		{
			return FMatrix(
				Scale.x * U.x, Scale.x * U.y, Scale.x * U.z, 0.0f,
				Scale.y * V.x, Scale.y * V.y, Scale.y * V.z, 0.0f,
				Scale.z * N.x, Scale.z * N.y, Scale.z * N.z, 0.0f,
				Origin.x, Origin.y, Origin.z, 1.0f
			);
		};

	FVector X = Controller->bLocalSpace
		? Controller->GetRelativeMatrix().TransformVector(FVector::Forward()).Normalize()
		: FVector::Forward();
	FVector Y = Controller->bLocalSpace
		? Controller->GetRelativeMatrix().TransformVector(FVector::Right()).Normalize()
		: FVector::Right();
	FVector Z = Controller->bLocalSpace
		? Controller->GetRelativeMatrix().TransformVector(FVector::Up()).Normalize()
		: FVector::Up();

	FVector DirToCamera = UCameraComponent::GetMainCamera()->GetRelativeLocation() - Controller->GetRelativeLocation();

	const float Sx = (DirToCamera.Dot(X) >= 0) ? 1.0f : -1.0f;
	const float Sy = (DirToCamera.Dot(Y) >= 0) ? 1.0f : -1.0f;
	const float Sz = (DirToCamera.Dot(Z) >= 0) ? 1.0f : -1.0f;

	{
		FVector U = Y * Sy;
		FVector V = Z * Sz;
		FVector N = U.Cross(V).Normalize();

		Handles[0]->LocalMatrix = MakeTransform(Origin, U, V, N, OScale);
	}

	{
		FVector U = Z * Sz;
		FVector V = X * Sx;
		FVector N = U.Cross(V).Normalize();
		Handles[1]->LocalMatrix = MakeTransform(Origin, U, V, N, OScale);
	}

	{
		FVector U = X * Sx;
		FVector V = Y * Sy;
		FVector N = U.Cross(V).Normalize();
		Handles[2]->LocalMatrix = MakeTransform(Origin, U, V, N, OScale);
	}
}

void GizmoRotationControlStrategy::UpdateRenderObjects()
{
	Handles[0]->RenderObj->World = Handles[0]->LocalMatrix;
	Handles[0]->RenderObj->Color =
		(Controller->HoverAxis == GizmoControllerAxis::X) ? FColor::Yellow() : Handles[0]->Color;
	Handles[1]->RenderObj->World = Handles[1]->LocalMatrix;
	Handles[1]->RenderObj->Color =
		(Controller->HoverAxis == GizmoControllerAxis::Y) ? FColor::Yellow() : Handles[1]->Color;
	Handles[2]->RenderObj->World = Handles[2]->LocalMatrix;
	Handles[2]->RenderObj->Color =
		(Controller->HoverAxis == GizmoControllerAxis::Z) ? FColor::Yellow() : Handles[2]->Color;
}

void GizmoRotationControlStrategy::BeginDrag(const Ray& ray)
{
	InitialObjectQuaternion = Controller->GetAttachedComponent()->GetRelativeQuaternion();
	AccumulatedAngle = 0.0f;
	GetCursorPos(&InitialCursorPos);
	ShowCursor(false);
}

void GizmoRotationControlStrategy::UpdateDrag(const Ray& ray)
{
	FVector worldAxis;
	switch (Controller->CurrentAxis)
	{
	case GizmoControllerAxis::X:
		worldAxis = FVector::Forward();
		break;
	case GizmoControllerAxis::Y:
		worldAxis = FVector::Right();
		break;
	case GizmoControllerAxis::Z:
		worldAxis = FVector::Up();
		break;
	}

	FVector axisDir = worldAxis;
	if (Controller->bLocalSpace)
	{
		axisDir = Controller->GetRelativeMatrix().TransformVector(worldAxis).Normalize();
	}

	POINT currPos;
	GetCursorPos(&currPos);

	int deltaX = currPos.x - InitialCursorPos.x;
	int deltaY = currPos.y - InitialCursorPos.y;

	UCameraComponent* camera = UCameraComponent::GetMainCamera();
	FVector screenOrigin = camera->WorldToScreen(Controller->GetAttachedComponent()->GetRelativeLocation());
	FVector screenAxisEnd = camera->WorldToScreen(Controller->GetAttachedComponent()->GetRelativeLocation() + axisDir);
	FVector screenAxisVector = (screenAxisEnd - screenOrigin).Normalize();

	FVector screenTangent = FVector(-screenAxisVector.y, screenAxisVector.x, 0.0f);

	if (deltaX == 0 && deltaY == 0) return;

	FQuat currQuat = InitialObjectQuaternion;
	FQuat deltaQuat;

	float sensitivity = 0.01f;
	FVector mouseDeltaVec = FVector((float)deltaX, (float)deltaY, 0.0f);
	float effectiveDelta = mouseDeltaVec.Dot(screenTangent);

	float deltaAngle = -effectiveDelta * sensitivity;

	AccumulatedAngle += deltaAngle;

	float applyAngle = AccumulatedAngle;
	if (bEnableSnap)
	{
		float snapStepRad = SnapStep * (MathHelper::PI / 180.0f);
		applyAngle = roundf(AccumulatedAngle / snapStepRad) * snapStepRad;
	}

	deltaQuat = FQuat::FromAxisAngle(worldAxis, applyAngle);

	if (Controller->bLocalSpace)
	{
		currQuat = currQuat * deltaQuat;
	}
	else
	{
		currQuat = deltaQuat * currQuat;
	}

	Controller->GetAttachedComponent()->SetRelativeQuaternion(currQuat);

	SetCursorPos(InitialCursorPos.x, InitialCursorPos.y);
}

void GizmoRotationControlStrategy::EndDrag()
{
	ShowCursor(true);
}

void GizmoRotationControlStrategy::SetDrawEnable(bool bEnable)
{
	for (FGizmoHandle* handle : Handles)
	{
		handle->RenderObj->bIsVisible = bEnable;
	}
}