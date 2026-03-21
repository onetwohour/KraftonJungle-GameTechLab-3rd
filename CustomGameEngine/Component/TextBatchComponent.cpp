#include "TextBatchComponent.h"
#include "Component/CameraComponent.h"
#include "Renderer/TextRenderObject.h"
#include "Renderer/Renderer.h"
#include "Renderer/Material.h"
#include "ResourceManager.h"
#include "World.h"

REGISTER_CLASS(UTextBatch)

UTextBatch::UTextBatch()
{
    type = EPrimitiveType::Text;
    Name = FName("Text");
}

UTextBatch::~UTextBatch() {}

void UTextBatch::Submit(const FString& Text, const FColor& Color, float Height, FVector Position, FRotator Rotation, FVector Scale)
{
    FTextEntry entry;
    entry.Text = Text;
    entry.Position = Position;
    entry.Scale = Scale;
    entry.Rotation = Rotation;
    entry.Color = Color;
    entry.Height = Height;
    Entries.push_back(entry);
}

void UTextBatch::Clear()
{
    Entries.clear();
}

void UTextBatch::CreateRenderObjects()
{
    URenderer* Renderer = GetWorld().GetRenderer();
    if (!Renderer)
        return;

    ResourceManager* RM = ResourceManager::GetInstance();

    TextRenderObject* TextObj = new TextRenderObject();
    TextObj->Initialize(
        Renderer->Device.Get(),
        Renderer->DeviceContext.Get(),
        &RM->GetMaterial(L"Shader/ShaderFont.hlsl"),
        &Renderer->FontAtlas);

	RenderObjs.push_back(TextObj);
    UpdateRenderObjects();
}

void UTextBatch::UpdateRenderObjects()
{
    RenderObjs[0]->World = GetRelativeMatrix();
    RenderObjs[0]->bIsSelected = bIsSelected;
}

void UTextBatch::PrepareForRender()
{
    auto* TextObj = dynamic_cast<TextRenderObject*>(RenderObjs[0]);
    if (!TextObj)
        return;

    UCameraComponent* Camera = UCameraComponent::GetMainCamera();
    if (!Camera)
        return;

	URenderer* Renderer = GetWorld().GetRenderer();
	if (!Renderer)
		return;

    for (const FTextEntry& Entry : Entries)
    {
		Renderer->FontAtlas.EnsureTextUTF8(Entry.Text);
    }

    TextObj->BuildFromEntries(Entries, Camera->SideDirection, Camera->UpDirection);
}