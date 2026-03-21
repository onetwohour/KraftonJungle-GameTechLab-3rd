#include "EditorSceneManager.h"
#include "ImGui/imgui.h"
#include "World.h"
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

	if (ImGui::TreeNodeEx("Primitives", ImGuiTreeNodeFlags_DefaultOpen))
	{
		for (USceneComponent* s : GetWorld().GetActiveScene()->SceneComponents)
		{
			ImGui::PushID(s);
			
			if (ImGui::Checkbox("## Visibility", &s->bIsVisible))
			{
				if (UPrimitiveComponent* prim = Cast<UPrimitiveComponent>(s))
				{
					if (prim->GetRenderObject())
					{
						prim->GetRenderObject()->bIsDirty = true;
					}
				}

				if (!s->bIsVisible && editor->GetSelectedComponent() == s)
				{
					editor->SelectComponent(nullptr);
				}
			}

			ImGui::SameLine();
			
			ImGuiTreeNodeFlags nodeFlags = ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

			if (editor->GetSelectedComponent() == s)
				nodeFlags |= ImGuiTreeNodeFlags_Selected;

			bool isOpen = ImGui::TreeNodeEx((void*)s, nodeFlags, "%s", s->Name.ToString().c_str());

			if (ImGui::IsItemClicked())
			{
				editor->SelectComponent(s);
			}

			ImGui::PopID();
		}
		ImGui::TreePop();
	}

	ImGui::End();
}