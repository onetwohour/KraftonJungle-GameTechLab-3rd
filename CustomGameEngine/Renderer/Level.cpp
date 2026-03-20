#include "Level.h"
#include "Component/SceneComponent.h"
#include "Component/GizmoComponent.h"
#include "Component/AxisComponent.h"
#include "Component/CameraComponent.h"
#include "Component/LineBatchComponent.h"

void FLevel::RegisterRenderObject(RenderObject* RenderObj, USceneComponent* Owner)
{
	if (RenderObj == nullptr) return;

	if (Owner != nullptr)
	{
		if (Cast<UGizmoComponent>(Owner))
		{
			RenderObj->ShowFlag = EShowFlag::Gizmo;
		}
		// Grid나 Axis는 Renderer의 메인 루프에서 continue되지 않고 RenderLineBatch까지
		// 도달해야 하므로 전부 일단 통과
		else if (Cast<ULineBatchComponent>(Owner))
		{
			RenderObj->ShowFlag = EShowFlag::All;
		}
		else if (Cast<UCameraComponent>(Owner))
		{
			RenderObj->ShowFlag = EShowFlag::Camera;
		}
		else
		{
			RenderObj->ShowFlag = EShowFlag::StaticMesh;
		}
	}
	else
	{
		RenderObj->ShowFlag = EShowFlag::StaticMesh;
	}
	
	RenderObjects.push_back(RenderObj);
}

// Renderer가 순회하는 리스트에서만 제거. 할당 해제는 UPrimitiveComponent에서.
void FLevel::UnregisterRenderObject(RenderObject* RenderObj)
{
	for (auto it = RenderObjects.begin(); it != RenderObjects.end(); it++)
	{
		if (*it == RenderObj)
		{
			RenderObjects.erase(it);
			return;
		}
	}
}

void FLevel::Clear()
{
	RenderObjects.clear();
}
