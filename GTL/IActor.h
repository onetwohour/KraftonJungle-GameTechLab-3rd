#pragma once
#include "URenderer.h"
#include "Structs.h"

class IActor
{
public:
	void Update();
	void Render(URenderer *renderer);
	FVector GetPosition();
	float GetRotation();
};

