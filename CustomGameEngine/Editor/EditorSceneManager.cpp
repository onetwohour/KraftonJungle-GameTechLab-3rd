#include "EditorSceneManager.h"
#include "ImGui/imgui.h"
#include "World.h"
#include "Component/CameraComponent.h"
#include "Logger.h"
#include "Editor/Editor.h"

EditorSceneManager::EditorSceneManager(Editor* editor)
{
	this->editor = editor;
}

EditorSceneManager::~EditorSceneManager()
{
}

void EditorSceneManager::Draw()
{
	ImGui::Begin("Scene Manager");

	ImGuiIO& io = ImGui::GetIO();
	const bool bCtrlDown = io.KeyCtrl;
	const bool bShiftDown = io.KeyShift;

	if (ImGui::TreeNodeEx("Primitives", ImGuiTreeNodeFlags_DefaultOpen))
	{
		for (USceneComponent* s : GetWorld().GetActiveScene()->SceneComponents)
		{
			ImGui::PushID(s);
			
			if (ImGui::Checkbox("## Visibility", &s->bIsVisible))
			{
				if (UPrimitiveComponent* prim = Cast<UPrimitiveComponent>(s))
				{
					GetWorld().bTextLabelDirty = true;
					prim->MarkRenderStateDirty();
				}

				if (!s->bIsVisible && editor->IsComponentSelected(s))
				{
					editor->RemoveSelection(s);
				}
			}

			ImGui::SameLine();
			
			ImGuiTreeNodeFlags nodeFlags = ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

			if (editor->IsComponentSelected(s))
				nodeFlags |= ImGuiTreeNodeFlags_Selected;

			bool isOpen = ImGui::TreeNodeEx((void*)s, nodeFlags, "%s", s->Name.ToString().c_str());
			(void)isOpen;

			if (ImGui::IsItemClicked())
			{
				editor->SelectComponent(s, bCtrlDown, bShiftDown);
			}

			if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
			{
				UCameraComponent* Camera = UCameraComponent::GetMainCamera();
				if (!Camera || !s)
					return;

				const FVector TargetLocation = s->GetRelativeLocation();

				const FVector Forward = Camera->Direction.GetSafeNormal();

				float Distance = s->GetRelativeScale3D().Length() * 5.0f;
				if (Distance < 10.0f)
					Distance = 10.0f;

				FVector NewCameraLocation = TargetLocation - Forward * Distance;
				Camera->SetRelativeLocation(NewCameraLocation);
			}
			
			ImGui::PopID();
		}
		ImGui::TreePop();
	}

	ImGui::End();
}
