#include "NameTypes.h"
#include "Logger.h"

int32 FNamePool::GetOrAdd(const FString& str)
{
	FString lowerStr = str;
	for (char& c : lowerStr)
	{
		c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
	}

	auto it = ComaprisonMap.find(lowerStr);
	if (it != ComaprisonMap.end())
	{
		return it->second;
	}

	int32 newIndex = static_cast<int32>(NameTable.size());
	NameTable.push_back(str);
	ComaprisonMap[lowerStr] = newIndex;

	return newIndex;
}

FString FNamePool::GetName(int32 index) const
{
	if (index >= 0 && index < static_cast<int32>(NameTable.size()))
	{
		return NameTable[index];
	}
	return FString();
}

int32 FNamePool::GetNextDisplayIndex(int32 comparisonIndex)
{
	int32& count = NameCounts[comparisonIndex];
	return count++;
}

FName::FName(const char* pStr)
{
	int32 index = FNamePool::Get().GetOrAdd(pStr);

	this->ComparisonIndex = index;
	this->DisplayIndex = 0;
}

FName::FName(FString& str)
{
	int32 index = FNamePool::Get().GetOrAdd(str);

	this->ComparisonIndex = index;
	this->DisplayIndex = 0;
}

FName::FName(const char* pStr, bool bGenerateDisplayIndex)
{
	int32 index = FNamePool::Get().GetOrAdd(pStr);
	this->ComparisonIndex = index;
	this->DisplayIndex = FNamePool::Get().GetNextDisplayIndex(index);
}

int32 FName::Compare(const FName& other) const
{
	if (ComparisonIndex < other.ComparisonIndex)
		return -1;
	else if (ComparisonIndex > other.ComparisonIndex)
		return 1;

	return 0;
}

bool FName::operator==(const FName& other) const
{
	return ComparisonIndex == other.ComparisonIndex;
}

FString FName::ToString() const
{
	FString name = FNamePool::Get().GetName(ComparisonIndex);

	return FString(name + "_" + std::to_string(DisplayIndex));
}
