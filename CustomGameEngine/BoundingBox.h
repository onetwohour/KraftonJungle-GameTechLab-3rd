#pragma once
#include "EngineTypes.h"
#include "Math/Vector.h"

struct FBoundingBox
{
	float MinX, MinY, MinZ;
	float MaxX, MaxY, MaxZ;

	static FBoundingBox FromPoints(TArray<FVector>& vertices)
	{
		FBoundingBox box;
		if (vertices.empty())
		{
			box.MinX = box.MinY = box.MinZ = 0.0f;
			box.MaxX = box.MaxY = box.MaxZ = 0.0f;
			return box;
		}

		box.MinX = box.MaxX = vertices[0].x;
		box.MinY = box.MaxY = vertices[0].y;
		box.MinZ = box.MaxZ = vertices[0].z;
		for (const auto& vertex : vertices)
		{
			if (vertex.x < box.MinX) box.MinX = vertex.x;
			if (vertex.y < box.MinY) box.MinY = vertex.y;
			if (vertex.z < box.MinZ) box.MinZ = vertex.z;
			if (vertex.x > box.MaxX) box.MaxX = vertex.x;
			if (vertex.y > box.MaxY) box.MaxY = vertex.y;
			if (vertex.z > box.MaxZ) box.MaxZ = vertex.z;
		}
		return box;
	}

	TArray<FVector> GetCorners() const
	{
		TArray<FVector> corners(8);
		corners[0] = FVector(MinX, MinY, MinZ);
		corners[1] = FVector(MaxX, MinY, MinZ);
		corners[2] = FVector(MinX, MaxY, MinZ);
		corners[3] = FVector(MaxX, MaxY, MinZ);
		corners[4] = FVector(MinX, MinY, MaxZ);
		corners[5] = FVector(MaxX, MinY, MaxZ);
		corners[6] = FVector(MinX, MaxY, MaxZ);
		corners[7] = FVector(MaxX, MaxY, MaxZ);
		return corners;
	}

	FBoundingBox Transform(const FMatrix& mat) const
	{
		TArray<FVector> corners = GetCorners();
		for (auto& corner : corners)
		{
			corner = mat.TransformPoint(corner);
		}
		return FromPoints(corners);
	}
};

