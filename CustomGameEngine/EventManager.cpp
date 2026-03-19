#include "EventManager.h"

TMap<FString, TArray<std::function<void()>>> EventManager::EventCallbacks;
