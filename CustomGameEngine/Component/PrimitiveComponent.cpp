#include "PrimitiveComponent.h"
#include "Renderer/Renderer.h"
#include "ResourceManager.h"
#include "World.h"

UPrimitiveComponent::UPrimitiveComponent()
{
}

UPrimitiveComponent::~UPrimitiveComponent()
{
	for (auto& renderObj : RenderObjs)
	{
		if (renderObj != nullptr)
			delete renderObj;
	}
}

EPrimitiveType UPrimitiveComponent::GetType()
{
	return type;
}

void UPrimitiveComponent::SetType(EPrimitiveType type)
{
	this->type = type;
}

void UPrimitiveComponent::SetRelativeLocation(const FVector& newLocation)
{
	USceneComponent::SetRelativeLocation(newLocation);
	MarkRenderStateDirty();
	GetWorld().bTextLabelDirty = true;
}

void UPrimitiveComponent::SetRelativeRotation(const FRotator& newRotation)
{
	USceneComponent::SetRelativeRotation(newRotation);
	MarkRenderStateDirty();
}

void UPrimitiveComponent::SetRelativeScale3D(const FVector& newScale)
{
	USceneComponent::SetRelativeScale3D(newScale);
	MarkRenderStateDirty();
	GetWorld().bTextLabelDirty = true;
}

void UPrimitiveComponent::SetRelativeQuaternion(FQuat newQuat)
{
	USceneComponent::SetRelativeQuaternion(newQuat);
	MarkRenderStateDirty();
}

void UPrimitiveComponent::SetText(const FString& InText)
{
	Text = InText;
	GetWorld().bTextLabelDirty = true;
}

void UPrimitiveComponent::OnComponentAdded()
{
	CreateRenderObjects();
	
	for (auto& renderObj : RenderObjs)
		FLevel::GetInstance().RegisterRenderObject(renderObj);
}

void UPrimitiveComponent::Update(float DeltaTime)
{
	if (!this->bIsVisible) return;
	
	TArray<FVector> corners = WorldBoundingBox.GetCorners();

	GetWorld().DrawDebugLine(corners[0], corners[1], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
	GetWorld().DrawDebugLine(corners[1], corners[3], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
	GetWorld().DrawDebugLine(corners[3], corners[2], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
	GetWorld().DrawDebugLine(corners[2], corners[0], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);

	// 2. 천장면 (Top)
	GetWorld().DrawDebugLine(corners[4], corners[5], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
	GetWorld().DrawDebugLine(corners[5], corners[7], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
	GetWorld().DrawDebugLine(corners[7], corners[6], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
	GetWorld().DrawDebugLine(corners[6], corners[4], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);

	// 3. 기둥 (Verticals)
	GetWorld().DrawDebugLine(corners[0], corners[4], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
	GetWorld().DrawDebugLine(corners[1], corners[5], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
	GetWorld().DrawDebugLine(corners[2], corners[6], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
	GetWorld().DrawDebugLine(corners[3], corners[7], FColor(1, 0, 0, 1), false, -1.0f, 0, 1.0f, EShowFlag::Debug);
}

void UPrimitiveComponent::CreateRenderObjects()
{
	if (VResource == nullptr)
		return;

	RenderObject* renderObj = new RenderObject();
	ResourceManager* RM = ResourceManager::GetInstance();
	renderObj->Geometry = this->VResource;
	renderObj->Material = &RM->GetMaterial(L"Shader/ShaderW0.hlsl");

	RenderObjs.push_back(renderObj);
	UpdateRenderObjects();
}

void UPrimitiveComponent::UpdateRenderObjects()
{
	for (auto& renderObj : RenderObjs)
	{
		if (renderObj == nullptr)
			continue;

		renderObj->bIsDirty = false;
		renderObj->World = GetRelativeMatrix();
		renderObj->bIsSelected = bIsSelected;
		renderObj->bIsVisible = this->bIsVisible;
	}

	WorldBoundingBox = LocalBoundingBox.Transform(GetRelativeMatrix());
}

const TArray<RenderObject*>& UPrimitiveComponent::GetRenderObjects()
{
	return RenderObjs;
}

void UPrimitiveComponent::MarkRenderStateDirty()
{
	for (auto& renderObj : RenderObjs)
	{
		if (renderObj != nullptr)
			renderObj->bIsDirty = true;
	}
}

void UPrimitiveComponent::MarkRenderStateDirty(int index)
{
	if (index >= 0 && index < RenderObjs.size() && RenderObjs[index] != nullptr)
	{
		RenderObjs[index]->bIsDirty = true;
	}
}

void UPrimitiveComponent::ResolveRenderStateDirty()
{
	UpdateRenderObjects();
	for (auto& renderObj : RenderObjs)
	{
		if (renderObj != nullptr)
			renderObj->bIsDirty = false;
	}
}

json::JSON UPrimitiveComponent::Serialize()
{
	json::JSON jsonObj = USceneComponent::Serialize();
	switch (type)
	{
	case EPrimitiveType::Sphere:
		jsonObj["Type"] = "Sphere";
		break;
	case EPrimitiveType::Cube:
		jsonObj["Type"] = "Cube";
		break;
	case EPrimitiveType::Triangle:
		jsonObj["Type"] = "Triangle";
		break;
	case EPrimitiveType::Plane:
		jsonObj["Type"] = "Plane";
		break;
	case EPrimitiveType::Text:
		jsonObj["Type"] = "Text";
		break;
	case EPrimitiveType::ParticleSubUV:
		jsonObj["Type"] = "ParticleSubUV";
		break;
	}
	return jsonObj;
}

void UPrimitiveComponent::Deserialize(json::JSON jsonObj)
{
	USceneComponent::Deserialize(jsonObj);

	if (jsonObj["Type"].ToString() == "Sphere")
		type = EPrimitiveType::Sphere;
	else if (jsonObj["Type"].ToString() == "Cube")
		type = EPrimitiveType::Cube;
	else if (jsonObj["Type"].ToString() == "Triangle")
		type = EPrimitiveType::Triangle;
	else if (jsonObj["Type"].ToString() == "Plane")
		type = EPrimitiveType::Plane;
	else if (jsonObj["Type"].ToString() == "Text")
		type = EPrimitiveType::Text;
	else if (jsonObj["Type"].ToString() == "ParticleSubUV")
		type = EPrimitiveType::ParticleSubUV;
}

REGISTER_CLASS(UPrimitiveComponent);
