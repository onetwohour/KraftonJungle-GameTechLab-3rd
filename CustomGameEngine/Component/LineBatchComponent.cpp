#include "LineBatchComponent.h"
#include "ResourceManager.h"
#include "Renderer/LineRenderObject.h"
#include <d3d11.h>

ULineBatchComponent::ULineBatchComponent()
{
	ResourceManager* RM = ResourceManager::GetInstance();
	VResource = &RM->GetGeometry("Line");

	Name = FName("LineBatchComponent", true);
}

ULineBatchComponent::~ULineBatchComponent()
{
}

void ULineBatchComponent::Update(float DeltaTime)
{
	MarkRenderStateDirty();
}

RenderObject* ULineBatchComponent::CreateRenderObject()
{
	ResourceManager* RM = ResourceManager::GetInstance();

	RenderObj = new LineRenderObject();
	RenderObj->Geometry = VResource;
	RenderObj->Material = &RM->GetMaterial(L"Shader/ShaderW0.hlsl");
	RenderObj->PrimitiveTopology = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;

	return RenderObj;
}

void ULineBatchComponent::UpdateRenderObject()
{
	LineRenderObject* LineRO = static_cast<LineRenderObject*>(RenderObj);
	LineRO->LineVertices.clear();

	for (FBatchedLine& Line : BatchedLines)
	{
		LineRO->LineVertices.push_back({ Line.Start.x, Line.Start.y, Line.Start.z, Line.Color.r, Line.Color.g, Line.Color.b, Line.Color.a  });
		LineRO->LineVertices.push_back({ Line.End.x, Line.End.y, Line.End.z, Line.Color.r, Line.Color.g, Line.Color.b, Line.Color.a });
	}

	BatchedLines.clear();
}

void ULineBatchComponent::DrawLine(const FVector& Start, const FVector& End, const FColor& Color, uint8_t DepthPriority, float Thickness, float LifeTime)
{
	// 구조체를 생성하여 배열에 추가 (언리얼의 BatchedLines.Add() 역할)
	BatchedLines.emplace_back(Start, End, Color, Thickness, LifeTime, DepthPriority);
	//UE_LOG("[System] Line data added to LineBatchComponent. (Total: %d)", BatchedLines.size());
}

REGISTER_CLASS(ULineBatchComponent)