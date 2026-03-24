#pragma once

#include <windows.h>
#include <functional>
#include "EngineTypes.h"
#include "Math/Vector.h"

class URenderer;
class Editor;
class UCameraComponent;
class UPicker;
class UTextBatch;
struct FViewport;

class EngineApp
{
public:
	EngineApp();
	~EngineApp();

public:
	bool Initialize(HINSTANCE hInstance);
	void Run();
	void Finalize();

private:
	void CreateEngineWindow();
	void ReleaseEngineWindow();

	void CreateDefaultResources();

	void EnsureUUIDTextBatch();
	void UpdateUUIDTextBatch();

	static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

private:
	HWND HWnd = nullptr;
	URenderer* Renderer = nullptr;
	Editor* EditorInst = nullptr;
	UPicker* Picker = nullptr;
	UTextBatch* UUIDTextBatch = nullptr;
	FViewport* Viewport = nullptr;
	bool bWasShowingUUID = false;
	bool bPrevShowUUID = false;
	bool bPrevShowText = false;
};

