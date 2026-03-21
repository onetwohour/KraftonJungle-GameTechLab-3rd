#include "AxisComponent.h"
#include "Renderer/Renderer.h"
#include "ResourceManager.h"

UAxisComp::UAxisComp()
{
	//type = EPrimitiveType::Axis;
	ResourceManager* RM = ResourceManager::GetInstance();
	VResource = &RM->GetGeometry("Axis");
}

UAxisComp::~UAxisComp()
{
}


void UAxisComp::Update(float DeltaTime)
{
}

void UAxisComp::CreateRenderObjects()
{
}

REGISTER_CLASS(UAxisComp);