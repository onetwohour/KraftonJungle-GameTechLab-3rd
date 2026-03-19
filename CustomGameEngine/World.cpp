#include "World.h"
#include "ObjectFactory.h"
#include "Component/CameraComponent.h"
#include "Component/PrimitiveComponent.h"
#include "EngineStatics.h"
#include "SerializeHelper.h"

UScene* UWorld::activeScene;
UScene* UWorld::permanentScene;

UWorld::UWorld() 
{
	permanentScene = Cast<UScene>(FObjectFactory::ConstructObject(UScene::GetClass()));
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

	delete permanentScene;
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
	UEngineStatics::NextUUID = 0;

	UE_LOG("Created new scene\n");
	return GetActiveScene();
}

void UWorld::SaveScene(FString sceneName)
{
	UScene* activeScene = GetWorld().GetActiveScene();
	activeScene->NextUUID = UEngineStatics::NextUUID;

	SerializeHelper::SaveAsJson(activeScene, sceneName + ".Scene");
	return;
}

UScene* UWorld::LoadScene(FString sceneName)
{
	const FString filePath = sceneName + ".Scene";
	
	UScene* loadedScene = SerializeHelper::LoadFromJson<UScene>(filePath);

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

void UWorld::RemoveSceneComponent(USceneComponent* toDespawn)
{
	// Remove render object first
	auto primToDespawn = Cast<UPrimitiveComponent>(toDespawn);
	if (primToDespawn != nullptr)
	{
		FLevel::GetInstance().UnregisterRenderObject(primToDespawn->GetRenderObject());
	}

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
	auto sceneComponents = activeScene->SceneComponents;
	for (USceneComponent* s : sceneComponents)
	{
		UPrimitiveComponent* primitive = Cast<UPrimitiveComponent>(s);
		if (primitive != nullptr)
		{
			if (primitive->GetRenderObject()->bIsDirty)
				primitive->ResolveRenderStateDirty();
		}
	}

	UCameraComponent* mainCamera = UCameraComponent::GetMainCamera();
	BillboardTextBatch.BeginFrame(mainCamera);

	if (bShowUUID && mainCamera)
	{
		for (USceneComponent* s : sceneComponents)
		{
			FVector pos = s->GetRelativeLocation();
			pos.z += 1.0f;
			BillboardTextBatch.Submit(std::to_string(s->UUID), pos, FColor(1, 1, 1, 1), 0.8f);
		}
	}

	BillboardTextBatch.EndFrame();
}

UWorld& GetWorld()
{
	return UWorld::GetInstance();
}