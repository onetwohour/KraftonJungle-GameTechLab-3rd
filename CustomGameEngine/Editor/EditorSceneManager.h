#pragma once
#include "Component/SceneComponent.h"

class Editor;
class USceneComponent;

struct EditorSceneManager
{
	EditorSceneManager(Editor* edtior);
	~EditorSceneManager();

	void Draw();

	Editor* editor;
	USceneComponent* AnchorComponent = nullptr;
};

