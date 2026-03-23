#include "TextBatchComponent.h"
#include "Component/CameraComponent.h"
#include "Renderer/TextRenderObject.h"
#include "Renderer/Renderer.h"
#include "Renderer/Material.h"
#include "ResourceManager.h"
#include "World.h"

#include <cmath>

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
    bEntriesDirty = true;
}

void UTextBatch::Clear()
{
    if (Entries.empty())
        return;

    Entries.clear();
    bEntriesDirty = true;
}

void UTextBatch::CreateRenderObjects()
{
    URenderer* Renderer = GetWorld().GetRenderer();
    if (!Renderer)
        return;

    ResourceManager* RM = ResourceManager::GetInstance();
    TextRenderObject* textRenderObj = new TextRenderObject();
	textRenderObj->Geometry = &RM->GetGeometry("TextBatch");
	textRenderObj->Material = &RM->GetMaterial(L"Shader/ShaderFont.hlsl");
	textRenderObj->FontAtlas = &RM->GetFontAtlas(L"ChosunCentennial_ttf.ttf");
    textRenderObj->ShowFlag = EShowFlag::StaticMesh;
	textRenderObj->PrimitiveTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    textRenderObj->bDepthEnabled = false;
    textRenderObj->Color = FColor::White();

    RenderObjs.push_back(textRenderObj);

    bEntriesDirty = true;
    bHasCachedCameraBasis = false;

    UpdateRenderObjects();
}

void UTextBatch::UpdateRenderObjects()
{
    if (RenderObjs.empty() || !RenderObjs[0])
        return;

    RenderObjs[0]->World = GetRelativeMatrix();
    RenderObjs[0]->bIsSelected = bIsSelected;
}

void UTextBatch::PrepareForRender()
{
    if (RenderObjs.empty() || !RenderObjs[0])
        return;

    auto* TextObj = dynamic_cast<TextRenderObject*>(RenderObjs[0]);
    if (!TextObj)
        return;

    UCameraComponent* Camera = UCameraComponent::GetMainCamera();
    if (!Camera)
        return;

    URenderer* Renderer = GetWorld().GetRenderer();
    if (!Renderer)
        return;

    const bool bCameraDirty =
        !bHasCachedCameraBasis ||
        !CachedCameraSide.IsNearlyEqual(Camera->SideDirection) ||
        !CachedCameraUp.IsNearlyEqual(Camera->UpDirection);

    if (bEntriesDirty)
    {
        for (const FTextEntry& Entry : Entries)
        {
            TextObj->FontAtlas->EnsureTextUTF8(Entry.Text);
        }
    }

    if (bEntriesDirty || bCameraDirty)
    {
        TextObj->BuildFromEntries(Entries, Camera->SideDirection, Camera->UpDirection);

        CachedCameraSide = Camera->SideDirection;
        CachedCameraUp = Camera->UpDirection;
        bHasCachedCameraBasis = true;
        bEntriesDirty = false;
    }
}