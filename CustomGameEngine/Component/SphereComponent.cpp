#include "SphereComponent.h"
#include "ResourceManager.h"
#include "Logger.h"

USphereComp::USphereComp()
{
	type = EPrimitiveType::Sphere;
	ResourceManager* RM = ResourceManager::GetInstance();
	VResource = &RM->GetGeometry("Sphere");

	Name = FName("Sphere", true);

	BoundingBox = FBoundingBox::FromPoints(VResource->Vertices);
}

USphereComp::~USphereComp()
{
}

REGISTER_CLASS(USphereComp);
