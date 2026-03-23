#include "World.h"
#include "ObjectFactory.h"
#include "Component/CameraComponent.h"
#include "Component/PrimitiveComponent.h"
#include "Component/TextBatchComponent.h"
#include "Component/GizmoComponent.h"
#include "EngineStatics.h"
#include "SerializeHelper.h"
#include <windows.h>

UScene* UWorld::activeScene;
UScene* UWorld::permanentScene;

UWorld::UWorld() 
{
	permanentScene = Cast<UScene>(FObjectFactory::ConstructObject(UScene::GetClass()));

	LineBatcher = Cast<ULineBatchComponent>(AddPermanentSceneComponent<ULineBatchComponent>());
	PersistentLineBatcher = Cast<ULineBatchComponent>(AddPermanentSceneComponent<ULineBatchComponent>());
	ForegroundLineBatcher = Cast<ULineBatchComponent>(FObjectFactory::ConstructObject(ULineBatchComponent::GetClass()));
}

ULineBatchComponent* UWorld::GetLineBatcher(bool bPersistentLines, uint8_t DepthPriority) const
{
	// 1. 우선순위가 높으면 Foreground 전용 배처
	if (DepthPriority > 0) // 예: 특정 값 이상은 최상단 출력
	{
		return ForegroundLineBatcher;
	}

	// 2. 지속 선(Persistent) 여부에 따라 선택
	return bPersistentLines ? PersistentLineBatcher : LineBatcher;
}

UWorld::~UWorld() {
	UnloadScene();

	// permanentScene 정리
	FLevel::GetInstance().Clear();
	for (auto it = permanentScene->SceneComponents.begin(); it != permanentScene->SceneComponents.end(); it++)
	{
		delete *it;
	}
	permanentScene->SceneComponents.clear();

	delete ForegroundLineBatcher;
	ForegroundLineBatcher = nullptr;

	delete permanentScene;
	permanentScene = nullptr;
}

UScene* UWorld::GetActiveScene()
{
	return activeScene;
}

void UWorld::SetActiveScene(UScene* scene)
{
	activeScene = scene;
}

UScene* UWorld::NewScene()
{
	if (GetActiveScene() != nullptr)
		UnloadScene();

	UScene* newScene = Cast<UScene>(FObjectFactory::ConstructObject(UScene::GetClass()));
	SetActiveScene(newScene);
	//UEngineStatics::NextUUID = 0;

	UE_LOG("Created new scene\n");
	return GetActiveScene();
}

void UWorld::SaveScene(FString sceneName)
{
	UScene* activeScene = GetWorld().GetActiveScene();

	activeScene->NextUUID = UEngineStatics::NextUUID;

	FWString wSceneName(sceneName.begin(), sceneName.end());

	OPENFILENAME ofn;
	wchar_t szFile[260] = { 0 };

	if (!sceneName.empty())
	{
		wcscpy_s(szFile, MAX_PATH, wSceneName.c_str());
	}

	ZeroMemory(&ofn, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = nullptr;
	ofn.lpstrFile = szFile;
	ofn.nMaxFile = sizeof(szFile);
	ofn.lpstrFilter = L"Scene Files\0*.Scene\0All Files\0*.*\0";
	ofn.nFilterIndex = 1;
	ofn.lpstrDefExt = L"Default";
	ofn.lpstrFileTitle = nullptr;
	ofn.nMaxFileTitle = 0;
	ofn.lpstrInitialDir = nullptr;
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	if (GetSaveFileName(&ofn) == TRUE)
	{
		FWString filePath = ofn.lpstrFile;
		SerializeHelper::SaveAsJson(activeScene, filePath);
	}

	return;
}

UScene* UWorld::LoadScene()
{
	FWString sceneName;

	OPENFILENAME ofn;
	wchar_t szFile[260] = { 0 };

	ZeroMemory(&ofn, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = nullptr;
	ofn.lpstrFile = szFile;
	ofn.nMaxFile = sizeof(szFile);
	ofn.lpstrFilter = L"Scene Files\0*.Scene\0All Files\0*.*\0";
	ofn.nFilterIndex = 1;
	ofn.lpstrFileTitle = nullptr;
	ofn.nMaxFileTitle = 0;
	ofn.lpstrInitialDir = nullptr;
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	if (GetSaveFileName(&ofn) == TRUE)
	{
		sceneName = ofn.lpstrFile;
	}
	
	UScene* loadedScene = SerializeHelper::LoadFromJson<UScene>(sceneName);

	if (loadedScene != nullptr)
	{
		if (GetActiveScene() != nullptr)
			UnloadScene();
		SetActiveScene(loadedScene);
		UEngineStatics::NextUUID = loadedScene->NextUUID;
	}

	return loadedScene;
}

void UWorld::UnloadScene()
{
	UScene* curScene = GetWorld().GetActiveScene();

	// loop 내에서의 삽입/삭제로 인한 오류 방지
	auto deleteList = curScene->SceneComponents;
	for (auto obj : deleteList)
	{
		RemoveSceneComponent(obj);
	}
	delete GetActiveScene();
	SetActiveScene(nullptr);
}

void UWorld::DrawDebugLine(FVector const& LineStart, FVector const& LineEnd, FColor const& Color, bool bPersistentLines, float LifeTime, uint8_t DepthPriority, float Thickness, EShowFlag Type)
{
	ULineBatchComponent* TargetBatcher = GetLineBatcher(bPersistentLines, DepthPriority);

	if (TargetBatcher)
	{
		// 지속 선이면 수명을 아주 길게 설정하거나 배처 내부 로직에 따라 처리
		float ActualLifeTime = bPersistentLines ? -1.0f : LifeTime;
		TargetBatcher->DrawLine(LineStart, LineEnd, Color, DepthPriority, Thickness, ActualLifeTime, Type);
	}
}

void UWorld::RemoveSceneComponent(USceneComponent* toDespawn)
{
	// Remove render object first
	auto primToDespawn = Cast<UPrimitiveComponent>(toDespawn);
	if (primToDespawn != nullptr)
	{
		TArray<RenderObject*> renderObjs = primToDespawn->GetRenderObjects();
		for (auto& renderObj : renderObjs)
		{
			FLevel::GetInstance().UnregisterRenderObject(renderObj);
		}
	}

	bTextLabelDirty = true;

	for (auto it = activeScene->SceneComponents.begin(); it != activeScene->SceneComponents.end(); it++)
	{
		if ((*it) == toDespawn)
		{
			delete toDespawn;
			activeScene->SceneComponents.erase(it);
			break;
		}
	}
}

void UWorld::Update(float deltaTime)
{
	permanentScene->Update(deltaTime);
	// TODO: 멀티 씬 구조에서 for each scene 루프 중첩 추가
	activeScene->Update(deltaTime);
}

void UWorld::OnBeforeRender()
{
	// TODO: 멀티 씬 구조에서 for each scene 루프 중첩 추가
	auto sceneComponents = permanentScene->SceneComponents;
	for (USceneComponent* s : sceneComponents)
	{
		UPrimitiveComponent* primitive = Cast<UPrimitiveComponent>(s);
		if (primitive != nullptr)
		{
			// TODO: Check each render object dirty flag instead of whole primitive
			TArray<RenderObject*> renderObjs = primitive->GetRenderObjects();
			for (auto& renderObj : renderObjs)
			{
				if (renderObj->bIsDirty)
					primitive->ResolveRenderStateDirty();
			}
		}
	}

	float AxisLength = 500.0f;

	// X축 (Red)
	DrawDebugLine(FVector(-AxisLength, 0, 0), FVector(AxisLength, 0, 0), FColor::Red(), false, 0, 0, 1.0f, EShowFlag::Axis);
	// Y축 (Green)
	DrawDebugLine(FVector(0, -AxisLength, 0), FVector(0, AxisLength, 0), FColor::Green(), false, 0, 0, 1.0f, EShowFlag::Axis);
	// Z축 (Blue)
	DrawDebugLine(FVector(0, 0, -AxisLength), FVector(0, 0, AxisLength), FColor::Blue(), false, 0, 0, 1.0f, EShowFlag::Axis);

	sceneComponents = activeScene->SceneComponents;
	for (USceneComponent* s : sceneComponents)
	{
		if (UPrimitiveComponent* primitive = Cast<UPrimitiveComponent>(s))
		{
			// TODO: Check each render object dirty flag instead of whole primitive
			TArray<RenderObject*> renderObjs = primitive->GetRenderObjects();
			for (auto& renderObj : renderObjs)
			{
				if (renderObj->bIsDirty)
					primitive->ResolveRenderStateDirty();
			}
		}
	}
}

UWorld& GetWorld()
{
	return UWorld::GetInstance();
}