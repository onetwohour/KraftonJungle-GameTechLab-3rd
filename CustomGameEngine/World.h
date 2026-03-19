#pragma once

#include "Singleton.h"
#include "Logger.h"		// TEST
#include "Scene.h"
#include "Renderer/Level.h"
#include "Renderer/BillboardTextBatch.h"
#include "Component/PrimitiveComponent.h"
#include "Component/LineBatchComponent.h"

class FLevel;

class UWorld : public UObject, public ISingleton<UWorld>
{
	friend class ISingleton<UWorld>;
private:
	UWorld();

	// Batch Line Rendering
	ULineBatchComponent* GetLineBatcher(bool bPersistentLines, uint8_t DepthPriority) const;
public:
	~UWorld() override;

	// === Scene Management
	UScene* GetActiveScene();
	void SetActiveScene(UScene*);
	UScene* NewScene();
	void SaveScene(FString sceneName);
	UScene* LoadScene(FString sceneName);
	void UnloadScene();
	// === Scene Management

	// Batch Line Rendering
	void DrawDebugLine(FVector const& LineStart, FVector const& LineEnd, FColor const& Color, bool bPersistentLines, float LifeTime, uint8_t DepthPriority, float Thickness);

public:
	template <typename T>
	T* AddSceneComponent(UScene* targetScene)
	{
		// TODO: 액터 개념 도입되면 USceneComponent 대신 UActor로 교체
		static_assert(std::is_base_of<USceneComponent, T>::value, "T must derive from USceneComponent");

		UObject* obj = FObjectFactory::ConstructObject(T::GetClass());
		T* instance = Cast<T>(obj);

		targetScene->SceneComponents.push_back(instance);

		instance->OnComponentAdded();
		//UE_LOG("Added new scene component with uuid = %d\n", obj->UUID);
		return instance;
	}

	template <typename T>
	T* AddSceneComponent()
	{
		return AddSceneComponent<T>(activeScene);
	}

	template <typename T>
	T* AddPermanentSceneComponent()
	{
		return AddSceneComponent<T>(permanentScene);
	}

	void RemoveSceneComponent(USceneComponent* toDespawn);

	void Update(float deltaTime);
	inline void InjectRenderer(URenderer* InRenderer) { Renderer = InRenderer; }
	void OnBeforeRender();

	FBillboardTextBatch& GetBillboardTextBatch() { return BillboardTextBatch; }
	const FBillboardTextBatch& GetBillboardTextBatch() const { return BillboardTextBatch; }

	void SetShowUUID(bool bInShowUUID) { bShowUUID = bInShowUUID; }
	bool IsShowUUID() const { return bShowUUID; }

private:
	static UScene* activeScene;
	static UScene* permanentScene;
	URenderer* Renderer;
	FBillboardTextBatch BillboardTextBatch;
	bool bShowUUID = true;

	// Batch Line Rendering
	ULineBatchComponent* LineBatcher;
	ULineBatchComponent* PersistentLineBatcher;
	ULineBatchComponent* ForegroundLineBatcher;
};

UWorld& GetWorld();