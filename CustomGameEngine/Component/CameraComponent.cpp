#include "CameraComponent.h"
#include "InputManager.h"
#include "Math/MathHelper.h"
#include "Math/Matrix.h"
#include "Math/Quaternion.h"
#include "Math/Vector.h"
#include "Math/Vector4.h"
#include "World.h"
#include "TimerManager.h"
#include "Logger.h"
#include "Viewport.h"
#include "Editor/Editor.h"
#include <algorithm>

UCameraComponent* UCameraComponent::mainCamera = nullptr;

UCameraComponent::UCameraComponent() : io(ImGui::GetIO())
{
	if (mainCamera != nullptr)
		UE_LOG("2 or more camera exist at the same time!\n");
	mainCamera = this;

	FViewport::OnResizeDelegate.AddRaw(this, &UCameraComponent::OnResize);
	Editor::OnEditorConfigLoaded.AddRaw(this, &UCameraComponent::ApplyConfig);
	Editor::OnEditorConfigSaveReady.AddRaw(this, &UCameraComponent::GatherConfig);
}

UCameraComponent::~UCameraComponent() {
	if (mainCamera == this)
		mainCamera = nullptr;

	FViewport::OnResizeDelegate.RemoveRaw(this);
	Editor::OnEditorConfigLoaded.RemoveRaw(this);
	Editor::OnEditorConfigSaveReady.RemoveRaw(this);
}

UCameraComponent* UCameraComponent::GetMainCamera()
{
	return mainCamera;
}

void UCameraComponent::Move(float DeltaTime) {
	FVector position = GetRelativeLocation();
	FVector deltaPos = FVector::Zero();

	if (InputManager::GetInstance().IsKeyHold('W')) {
		deltaPos = deltaPos + FVector::Forward() * MoveSpeed;
	}
	if (InputManager::GetInstance().IsKeyHold('S')) {
		deltaPos = deltaPos + FVector::Forward() * -MoveSpeed;
	}
	if (InputManager::GetInstance().IsKeyHold('D')) {
		deltaPos = deltaPos + FVector::Right() * MoveSpeed;
	}
	if (InputManager::GetInstance().IsKeyHold('A')) {
		deltaPos = deltaPos + FVector::Right() * -MoveSpeed;
	}

	deltaPos = GetRelativeRotation().ToMatrix().TransformVector(deltaPos);

	if (InputManager::GetInstance().IsKeyHold('E')) {
		deltaPos = deltaPos + FVector::Up() * MoveSpeed;
	}
	if (InputManager::GetInstance().IsKeyHold('Q')) {
		deltaPos = deltaPos + FVector::Up() * -MoveSpeed;
	}

	deltaPos = deltaPos * DeltaTime;

	position = position + deltaPos;

	SetRelativeLocation(position);
}

void UCameraComponent::HandleRotate(float DeltaTime)
{
	FRotator eulerAngle = GetRelativeRotation();

	float newPitch = eulerAngle.Pitch + (InputManager::GetInstance().MouseDelta.y * RotateSensitivity);
	eulerAngle.Pitch = MathHelper::Clamp(newPitch, -89.9f, 89.9f);
	eulerAngle.Yaw = eulerAngle.Yaw + (InputManager::GetInstance().MouseDelta.x * RotateSensitivity);

	SetRelativeRotation(eulerAngle);
}

void UCameraComponent::HandleOrbitRotate(float DeltaTime)
{
	FRotator eulerAngle = GetRelativeRotation();

	float newPitch = eulerAngle.Pitch + (InputManager::GetInstance().MouseDelta.y * RotateSensitivity);
	newPitch = MathHelper::Clamp(newPitch, -89.9f, 89.9f);
	eulerAngle.Pitch = newPitch;
	eulerAngle.Yaw = eulerAngle.Yaw + (InputManager::GetInstance().MouseDelta.x * RotateSensitivity);

	SetRelativeRotation(eulerAngle);

	FMatrix RotMatrix = GetRelativeRotation().ToMatrix();
	FVector ForwardBase = FVector::Forward();
	FVector ForwardVec = RotMatrix.TransformVector(ForwardBase).Normalize();

	SetRelativeLocation(FocusPoint - ForwardVec * FocusLength);
}

void UCameraComponent::OnResize(int NewWidth, int NewHeight) {
	if (NewHeight == 0) return;
	ScreenWidth = static_cast<float>(NewWidth);
	ScreenHeight = static_cast<float>(NewHeight);
	AspectRatio = static_cast<float>(NewWidth) / static_cast<float>(NewHeight);
}

void UCameraComponent::Update(float deltaTime) {
	HandleCameraMove(deltaTime);
	UpdateCameraMatrices();
}

void UCameraComponent::HandleCameraMove(float deltaTime)
{
	if (!io.WantCaptureKeyboard && !io.WantCaptureMouse)
	{
		if (InputManager::GetInstance().IsKeyHold(VK_RBUTTON))
		{
			Move(deltaTime);
			HandleRotate(deltaTime);
		}
		else if (InputManager::GetInstance().IsKeyHold(VK_LBUTTON)
			&& InputManager::GetInstance().IsKeyHold(VK_MENU))
		{
			HandleOrbitRotate(deltaTime);
		}
		if (InputManager::GetInstance().IsKeyHold('F')
			&& GetWorld().GetActiveScene()->IsCompSelected)
		{
			// TODO: 오브젝트 포커싱 재구현
			// SetPosition(EditorInst->GetSelectedComponent()->GetRelativeLocation() - Direction * FocusLength);
		}
	}
}

void UCameraComponent::UpdateCameraMatrices()
{
	FMatrix RotMatrix = GetRelativeRotation().ToMatrix();

	Direction = RotMatrix.TransformVector(FVector::Forward()).Normalize();
	SideDirection = FVector::Up().Cross(Direction);
	UpDirection = Direction.Cross(SideDirection);

	auto position = GetRelativeLocation();
	FocusPoint = position + Direction * FocusLength;
	View = FMatrix::ViewMatrix(position, FocusPoint, UpDirection);
	if (!IsOrthographic)
		Projection = FMatrix::PerspectiveMatrix(Fov, AspectRatio, NearPlane, FarPlane);
	else
		Projection = FMatrix::OrthographicMatrix(OrthoHeight, AspectRatio, NearPlane, FarPlane);

	ViewProjection = View * Projection;
}

FVector UCameraComponent::WorldToScreen(const FVector& worldPos) const
{
	FVector clipSpacePos = ViewProjection.TransformPoint(worldPos);
	if (clipSpacePos.z == 0.0f) return FVector(-1.0f, -1.0f, -1.0f);

	FVector ndcSpacePos = clipSpacePos / clipSpacePos.z;
	float screenX = (ndcSpacePos.x + 1.0f) * 0.5f * ScreenWidth;
	float screenY = (1.0f - (ndcSpacePos.y + 1.0f) * 0.5f) * ScreenHeight;

	return FVector(screenX, screenY, ndcSpacePos.z);
}

Ray UCameraComponent::ScreenPointToRay(int x, int y)
{
	//Screen Space -> NDC Space
	float ndcX = (2.0f * (static_cast<float>(x) + 0.5f)) / ScreenWidth - 1.0f;
	float ndcY = 1.0f - (2.0f * (static_cast<float>(y) + 0.5f)) / ScreenHeight;
	//NDC -> View Space
	FVector4 Near = FVector4(ndcX, ndcY, 1.f, 1.f);
	FVector4 Far = FVector4(ndcX, ndcY, 0.f, 1.f);
	FMatrix InvProjMat = GetProjectionMatrix().Inverse();
	FVector4 NearView = Near * InvProjMat;
	FVector4 FarView = Far * InvProjMat;
	NearView = NearView * (1.0f / NearView.w);
	FarView = FarView * (1.0f / FarView.w);
	//View Space -> World Space
	FMatrix InvView = GetViewMatrix().Inverse();
	FVector4 NearWorld4 = NearView * InvView;
	FVector4 FarWorld4 = FarView * InvView;
	FVector NearWorld = FVector(NearWorld4.x, NearWorld4.y, NearWorld4.z);
	FVector FarWorld = FVector(FarWorld4.x, FarWorld4.y, FarWorld4.z);
	return Ray(NearWorld, FarWorld - NearWorld);
}

void UCameraComponent::ApplyConfig(const EditorConfig& config)
{
	MoveSpeed = config.CameraMoveSpeed;
	RotateSensitivity = config.CameraRotationSpeed;
}

void UCameraComponent::GatherConfig(EditorConfig& config)
{
	config.CameraMoveSpeed = MoveSpeed;
	config.CameraRotationSpeed = RotateSensitivity;
}

REGISTER_CLASS(UCameraComponent);