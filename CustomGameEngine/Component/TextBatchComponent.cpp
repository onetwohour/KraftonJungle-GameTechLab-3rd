#include "TextBatchComponent.h"
#include "Component/CameraComponent.h"
#include "Renderer/TextRenderObject.h"
#include "Renderer/Renderer.h"
#include "Renderer/Material.h"
#include "ResourceManager.h"
#include "World.h"

#include <cmath>

REGISTER_CLASS(UTextBatch)

namespace
{
    static bool NearlyEqualFloat(float A, float B, float Epsilon = 0.0001f)
    {
        return std::fabs(A - B) <= Epsilon;
    }

    static bool NearlyEqualVector(const FVector& A, const FVector& B, float Epsilon = 0.0001f)
    {
        return NearlyEqualFloat(A.x, B.x, Epsilon) &&
            NearlyEqualFloat(A.y, B.y, Epsilon) &&
            NearlyEqualFloat(A.z, B.z, Epsilon);
    }
}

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

    TextRenderObject* TextObj = new TextRenderObject();
    TextObj->Initialize(
        Renderer->Device.Get(),
        Renderer->DeviceContext.Get(),
        &RM->GetMaterial(L"Shader/ShaderFont.hlsl"),
        &Renderer->FontAtlas);

    RenderObjs.push_back(TextObj);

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
        !NearlyEqualVector(CachedCameraSide, Camera->SideDirection) ||
        !NearlyEqualVector(CachedCameraUp, Camera->UpDirection);

    if (bEntriesDirty)
    {
        for (const FTextEntry& Entry : Entries)
        {
            Renderer->FontAtlas.EnsureTextUTF8(Entry.Text);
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