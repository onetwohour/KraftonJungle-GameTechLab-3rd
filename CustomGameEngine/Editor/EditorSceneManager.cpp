#include "EditorSceneManager.h"
#include "ImGui/imgui.h"
#include "World.h"
#include "Logger.h"

EditorSceneManager::EditorSceneManager()
{
}

EditorSceneManager::~EditorSceneManager()
{
}

void EditorSceneManager::Draw()
{
	ImGui::Begin("Scene Manager");

	if (ImGui::TreeNode("Primitives"))
	{
		for (USceneComponent* s : GetWorld().GetActiveScene()->SceneComponents)
		{
			ImGui::Text("%s", s->Name.ToString().c_str());
		}
		ImGui::TreePop();
	}

	ImGui::End();
}