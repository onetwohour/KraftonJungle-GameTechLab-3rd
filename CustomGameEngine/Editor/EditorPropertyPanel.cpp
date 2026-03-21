#include "EditorPropertyPanel.h"
#include "Editor.h"
#include "ImGui/imgui.h"
#include "Component/PrimitiveComponent.h"	
#include "Component/SceneComponent.h"
#include "Component/ParticleSubUVComponent.h"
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

			FString Text = primitive->GetText();
			char Buffer[1000] = {};
			strncpy_s(Buffer, Text.c_str(), sizeof(Buffer));
			if (ImGui::InputText((const char*)u8"Text", Buffer, sizeof(Buffer)))
			{
				primitive->SetText(Buffer);
			}
		}

		if (selectedComponent->IsA(UParticleSubUVComp::GetClass()))
		{
			UParticleSubUVComp* Particle = Cast<UParticleSubUVComp>(selectedComponent);
			const wchar_t* Path = Particle->GetTexturePath();
			char Buffer[1000] = {};size_t convertedChars = 0;
			wcstombs_s(&convertedChars, Buffer, sizeof(Buffer), Path, _TRUNCATE);
			if (ImGui::InputText((const char*)u8"Image Path:", Buffer, sizeof(Buffer), ImGuiInputTextFlags_EnterReturnsTrue))
			{
				wchar_t WBuffer[1000] = {};
				mbstowcs_s(&convertedChars, WBuffer, sizeof(WBuffer) / sizeof(wchar_t), Buffer, _TRUNCATE);
				if (GetFileAttributesW(WBuffer) != INVALID_FILE_ATTRIBUTES)
					Particle->SetTexture(WBuffer);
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
