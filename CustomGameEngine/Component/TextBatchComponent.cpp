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
    GlyphMap = BuildDefaultGlyphMap();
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

RenderObject* UTextBatch::CreateRenderObject()
{
    URenderer* Renderer = GetWorld().GetRenderer();
    if (!Renderer)
        return nullptr;

    ResourceManager* RM = ResourceManager::GetInstance();

    TextRenderObject* TextObj = new TextRenderObject();
    TextObj->Initialize(
        Renderer->Device.Get(),
        Renderer->DeviceContext.Get(),
        &RM->GetMaterial(L"Shader/ShaderFont.hlsl"),
        &Renderer->FontAtlas);

    RenderObj = TextObj;
    UpdateRenderObject();
    return RenderObj;
}

void UTextBatch::UpdateRenderObject()
{
    if (!RenderObj)
        return;

    RenderObj->World = GetRelativeMatrix();
    RenderObj->bIsSelected = bIsSelected;
}

void UTextBatch::PrepareForRender()
{
    auto* TextObj = dynamic_cast<TextRenderObject*>(GetRenderObject());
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