#pragma once
#include "EngineTypes.h"
#include "MulticastDelegate.h"

DECLARE_MULTICAST_DELEGATE(FOnResizeDelegate, int32, int32)

struct FViewport
{
	int32 X;
	int32 Y;
	int32 Width;
	int32 Height;

	FViewport()
		: X(0), Y(0), Width(0), Height(0)
	{
	}

	FViewport(int32 InX, int32 InY, int32 InWidth, int32 InHeight)
		: X(InX), Y(InY), Width(InWidth), Height(InHeight)
	{
	}

	void SetViewport(int32 InWidth, int32 InHeight)
	{
		Width = InWidth;
		Height = InHeight;
		OnResizeDelegate.Broadcast(Width, Height);
	}

	static FOnResizeDelegate OnResizeDelegate;
};;