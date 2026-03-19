#pragma once
#include "EngineTypes.h"

struct FNamePool
{
	TArray<FString> NameTable;
	TMap<FString, int32> ComaprisonMap;

	static FNamePool& Get()
	{
		static FNamePool instance;
		return instance;
	}

	int32 GetOrAdd(const FString& str);
	FString GetName(int32 index) const;
};

struct FName
{
	int32 DisplayIndex = 0;
	int32 ComparisonIndex = 0;

	FName() : ComparisonIndex(0), DisplayIndex(0) {}
	FName(const char* pStr);
	FName(FString& str);

	int32 Compare(const FName& other) const;
	bool operator==(const FName& other) const;

	FString ToString() const;
};
