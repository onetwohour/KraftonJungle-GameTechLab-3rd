#include "TextComponent.h"
#include "World.h"
#include "ImGui/imgui.h"

static char TextBuffer[256];

UTextComponent::UTextComponent()
{
	type = EPrimitiveType::Text;
	Name = FName("Text");
	SetText(FString("New Text"));
}

UTextComponent::~UTextComponent()
{
}

void UTextComponent::UpdateRenderObjects()
{
	GetWorld().bTextLabelDirty = true;
}

void UTextComponent::DrawProperties()
{
	UPrimitiveComponent::DrawProperties();

	strncpy_s(TextBuffer, Text.c_str(), sizeof(TextBuffer));

	if (ImGui::InputText("Text", TextBuffer, sizeof(TextBuffer)))
	{
		SetText(TextBuffer);
	}
}

REGISTER_CLASS(UTextComponent);