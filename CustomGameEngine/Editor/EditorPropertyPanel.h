#pragma once

class Editor;
class USceneComponent;

struct EditorPropertyPanel
{
	EditorPropertyPanel(Editor* parent);
	~EditorPropertyPanel();

	void Draw(USceneComponent* selectedComponent);
	void RemoveSelected(USceneComponent* selectedComponent);

private:
	Editor* editor = nullptr;

	USceneComponent* CachedComponent = nullptr;
	char TextBuffer[1000] = {};
	char ImagePathBuffer[1000] = {};
};

