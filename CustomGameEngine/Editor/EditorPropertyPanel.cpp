#include "EditorPropertyPanel.h"
#include "Editor.h"
#include "ImGui/imgui.h"
#include "Component/PrimitiveComponent.h"	
#include "Component/SceneComponent.h"
#include "World.h"

EditorPropertyPanel::EditorPropertyPanel(Editor* parent) : editor(parent)
{
}

EditorPropertyPanel::~EditorPropertyPanel()
{
}

void EditorPropertyPanel::Draw(USceneComponent* selectedComponent)
{
	ImGui::SetNextWindowPos(ImVec2(500, 50), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(300, 300), ImGuiCond_FirstUseEver);

	ImGui::Begin("Jungle Property Panel");

	if (selectedComponent)
	{
		selectedComponent->DrawProperties();
		
		if (selectedComponent->IsA(UPrimitiveComponent::GetClass()))
		{
			UPrimitiveComponent* primitive = Cast<UPrimitiveComponent>(selectedComponent);
			primitive->MarkRenderStateDirty();

			FString Text = primitive->GetText();
			char Buffer[1000] = {};
			strncpy_s(Buffer, Text.c_str(), sizeof(Buffer));
			if (ImGui::InputText("Text", Buffer, sizeof(Buffer)))
			{
				primitive->SetText(Buffer);
			}
		}

		if (ImGui::Button("Delete", { 100, 30 }))
		{
			RemoveSelected(selectedComponent);
		}
	}

	ImGui::End();
}

void EditorPropertyPanel::RemoveSelected(USceneComponent* selectedComponent)
{
	GetWorld().RemoveSceneComponent(selectedComponent);
	editor->SelectComponent(nullptr);
}
