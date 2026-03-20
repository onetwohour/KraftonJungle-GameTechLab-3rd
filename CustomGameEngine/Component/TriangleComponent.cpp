#include "TriangleComponent.h"
#include "ResourceManager.h"

UTriangleComp::UTriangleComp()
{
	type = EPrimitiveType::Triangle;
	ResourceManager* RM = ResourceManager::GetInstance();
	VResource = &RM->GetGeometry("Triangle");

	Name = FName("Triangle", true);

	LocalBoundingBox = FBoundingBox::FromPoints(VResource->Vertices);
}

UTriangleComp::~UTriangleComp()
{
}

REGISTER_CLASS(UTriangleComp);
