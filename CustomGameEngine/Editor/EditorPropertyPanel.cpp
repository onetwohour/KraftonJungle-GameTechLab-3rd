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

    if (selectedComponent != CachedComponent)
    {
        CachedComponent = selectedComponent;

        memset(TextBuffer, 0, sizeof(TextBuffer));
        memset(ImagePathBuffer, 0, sizeof(ImagePathBuffer));

        if (selectedComponent)
        {
            if (selectedComponent->IsA(UPrimitiveComponent::GetClass()))
            {
                UPrimitiveComponent* primitive = Cast<UPrimitiveComponent>(selectedComponent);
                strncpy_s(TextBuffer, primitive->GetText().c_str(), sizeof(TextBuffer));
            }

            if (selectedComponent->IsA(UParticleSubUVComp::GetClass()))
            {
                UParticleSubUVComp* particle = Cast<UParticleSubUVComp>(selectedComponent);
                size_t convertedChars = 0;
                wcstombs_s(&convertedChars, ImagePathBuffer, sizeof(ImagePathBuffer),
                    particle->GetTexturePath(), _TRUNCATE);
            }
        }
    }

    if (selectedComponent)
    {
        ImGui::PushID(selectedComponent);

        selectedComponent->DrawProperties();

        if (selectedComponent->IsA(UPrimitiveComponent::GetClass()))
        {
            UPrimitiveComponent* primitive = Cast<UPrimitiveComponent>(selectedComponent);

            if (ImGui::InputText("Text##Primitive", TextBuffer, sizeof(TextBuffer)))
            {
                primitive->SetText(TextBuffer);
            }
        }

        if (selectedComponent->IsA(UParticleSubUVComp::GetClass()))
        {
            UParticleSubUVComp* particle = Cast<UParticleSubUVComp>(selectedComponent);

            if (ImGui::InputText("Image Path##Particle", ImagePathBuffer, sizeof(ImagePathBuffer),
                ImGuiInputTextFlags_EnterReturnsTrue))
            {
                wchar_t WBuffer[1000] = {};
                size_t convertedChars = 0;
                mbstowcs_s(&convertedChars, WBuffer, _countof(WBuffer), ImagePathBuffer, _TRUNCATE);

                if (GetFileAttributesW(WBuffer) != INVALID_FILE_ATTRIBUTES)
                {
                    particle->SetTexture(WBuffer);
                }
            }
        }

        if (ImGui::Button("Delete##Component", { 100, 30 }))
        {
            RemoveSelected(selectedComponent);
        }

        ImGui::PopID();
    }

    ImGui::End();
}

void EditorPropertyPanel::RemoveSelected(USceneComponent* selectedComponent)
{
	editor->SelectComponent(nullptr);
	GetWorld().RemoveSceneComponent(selectedComponent);
}
