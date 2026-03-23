#pragma once

#include "Component/CameraComponent.h"
#include "EngineTypes.h"
#include "json.h"

struct EditorConfig
{
    bool bShowUUID = true;
	bool bShowText = true;
	float CameraMoveSpeed = 10.0f;
	float CameraRotationSpeed = 0.5f;
	float GridSize = 10.0f;

	std::string ToJson()
	{
		return ToJson(this);
	}

	static FString ToJson(EditorConfig* config)
	{
		json::JSON json;
		json["CameraMoveSpeed"] = config->CameraMoveSpeed;
		json["CameraRotationSpeed"] = config->CameraRotationSpeed;
		json["GridSize"] = config->GridSize;

		return json.dump();
	}

	static EditorConfig* FromJson(const FString& jsonStr)
	{
		json::JSON obj;
		obj = json::JSON::Load(jsonStr);

		EditorConfig* config = new EditorConfig();
		config->CameraMoveSpeed = obj["CameraMoveSpeed"].ToFloat();
		config->CameraRotationSpeed = obj["CameraRotationSpeed"].ToFloat();
		config->GridSize = obj["GridSize"].ToFloat();

		return config;
	}
};