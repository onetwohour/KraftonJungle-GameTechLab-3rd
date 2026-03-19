#pragma once

#include <functional>
#include "EngineTypes.h"

class EventManager
{
public:
	static void Register(const FString& eventName, std::function<void()> callback)
	{
		EventCallbacks[eventName].push_back(callback);
	}

	static void Invoke(const FString& eventName)
	{
		if (EventCallbacks.find(eventName) != EventCallbacks.end())
		{
			for (const auto& callback : EventCallbacks[eventName])
			{
				callback();
			}
		}
	}

	static TMap<FString, TArray<std::function<void()>>> EventCallbacks;
};

