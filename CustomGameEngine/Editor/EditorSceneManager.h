#pragma once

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

