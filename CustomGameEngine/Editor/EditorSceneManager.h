#pragma once

class Editor;

struct EditorSceneManager
{
	EditorSceneManager(Editor* edtior);
	~EditorSceneManager();

	void Draw();

	Editor* editor;
};

