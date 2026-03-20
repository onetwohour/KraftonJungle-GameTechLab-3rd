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
			ImGuiTreeNodeFlags nodeFlags = ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

			if (editor->GetSelectedComponent() == s)
				nodeFlags |= ImGuiTreeNodeFlags_Selected;

			bool isOpen = ImGui::TreeNodeEx((void*)s, nodeFlags, "%s", s->Name.ToString().c_str());

			if (ImGui::IsItemClicked())
			{
				editor->SelectComponent(s);
			}
		}
		ImGui::TreePop();
	}

	ImGui::End();
}