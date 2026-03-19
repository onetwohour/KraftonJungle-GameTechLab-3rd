#include "TriangleComponent.h"
#include "ResourceManager.h"

UTriangleComp::UTriangleComp()
{
	type = EPrimitiveType::Triangle;
	ResourceManager* RM = ResourceManager::GetInstance();
	VResource = &RM->GetGeometry("Triangle");

	Name = FName("Triangle", true);
}

UTriangleComp::~UTriangleComp()
{
}

REGISTER_CLASS(UTriangleComp);
