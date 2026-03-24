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

void UTextBatch::Update(float deltaTime)
{
    // TODO: Configuration 전역 접근 가능하게 변경 후 수정
    const bool bShowUUID = URenderer::GetRenderState().bShowUUID;
    const bool bShowText = URenderer::GetRenderState().bShowText;

    if (!bShowUUID && !bShowText)
    {
        if (bWasShowingUUID)
        {
            Clear();
            bWasShowingUUID = false;
			GetWorld().bTextLabelDirty = true;
        }
        MarkRenderStateDirty();
        return;
	}

	const bool bShowFlagsChanged = (bPrevShowUUID != bShowUUID) || (bPrevShowText != bShowText);

    if (!GetWorld().bTextLabelDirty && !bShowFlagsChanged && bWasShowingUUID)
    {
        MarkRenderStateDirty();
		bPrevShowUUID = bShowUUID;
		bPrevShowText = bShowText;
        return;
    }

    GetWorld().bTextLabelDirty = false;
    Clear();

	// TODO: 직접 scene을 순회하지 말고, 텍스트 레이블이 필요한 컴포넌트에서 직접 TextBatch에 등록하는 방식으로 변경
    if (UScene* activeScene = GetWorld().GetActiveScene())
    {
        for (USceneComponent* s : activeScene->SceneComponents)
        {
            if (!s) continue;
			UPrimitiveComponent* primitive = Cast<UPrimitiveComponent>(s);
			if (!primitive || !primitive->bIsVisible) continue;

            // UUID 디버그 텍스트와, 일반 텍스트 분리 필요
            FString displayText;
            if (bShowText && !primitive->GetText().empty())
                displayText = primitive->GetText();
            if (bShowUUID)
            {
                if (!displayText.empty())
                    displayText += "\n";
				displayText += "UUID: " + std::to_string(primitive->UUID);
            }
            if (!displayText.empty())
            {
				FVector position = primitive->GetRelativeLocation();
				position.z = primitive->ComputeWorldBoundingBox().MaxZ;
                Submit(displayText, FColor::White(), 0.8f, position + FVector(0, 0, 1.5f), s->GetRelativeRotation(), FVector::One());
			}
        }
	}

    bWasShowingUUID = true;
    bPrevShowUUID = bShowUUID;
    bPrevShowText = bShowText;
    MarkRenderStateDirty();
}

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
	textRenderObj->Material = &RM->GetMaterial(L"Shader/ShaderFontFixed.hlsl");
	if (bUseStaticAtlas)
		textRenderObj->FontAtlas = &RM->GetStaticFontAtlas(L"ChosunCentennial_ttf.png");
	else
		textRenderObj->FontAtlas = &RM->GetDynamicFontAtlas(L"Pretendard-Medium.ttf");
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

    auto* TextObj = dynamic_cast<TextRenderObject*>(RenderObjs[0]);
    if (!TextObj)
        return;

    UCameraComponent* Camera = UCameraComponent::GetMainCamera();
    if (!Camera)
        return;

    URenderer* Renderer = GetWorld().GetRenderer();
    if (!Renderer)
        return;

    if (bEntriesDirty)
    {
        for (const FTextEntry& Entry : Entries)
        {
            TextObj->FontAtlas->EnsureTextUTF8(Entry.Text);
        }
    }

    if (bEntriesDirty)
    {
        TextObj->BuildFromEntries(Entries);

        bHasCachedCameraBasis = true;
        bEntriesDirty = false;
    }
}
