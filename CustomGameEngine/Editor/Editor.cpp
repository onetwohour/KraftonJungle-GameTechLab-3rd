#include "Editor.h"
#include "EditorConfig.h"
#include "EditorConsole.h"
#include "EditorControlPanel.h"
#include "EditorPropertyPanel.h"
#include "EditorStatPanel.h"
#include "EditorToolbar.h"
#include "EditorSceneManager.h"
#include "Gizmo.h"
#include "Component/GizmoComponent.h"
#include "Component/SceneComponent.h"
#include "Component/PrimitiveComponent.h"
#include "SerializeHelper.h"
#include "World.h"
#include "Renderer/Renderer.h"
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

FOnEditorConfigLoaded Editor::OnEditorConfigLoaded;
FOnEditorConfigSaveReady Editor::OnEditorConfigSaveReady;

Editor::Editor()
{
	Config = new EditorConfig();
	ControlPanel = new EditorControlPanel(this);
	Console = new EditorConsole();
	PropertyPanel = new EditorPropertyPanel(this);
	StatPanel = new EditorStatPanel();
	SceneManager = new EditorSceneManager(this);
}

Editor::~Editor()
{
	delete Config;
	delete ControlPanel;
	delete Console;
	delete PropertyPanel;
	delete StatPanel;
	delete SceneManager;
}

bool Editor::Initialize(HWND hWnd, ID3D11Device* device, ID3D11DeviceContext* deviceContext)
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	ImGui_ImplWin32_Init(hWnd);
	ImGui_ImplDX11_Init(device, deviceContext);

	io.Fonts->AddFontFromFileTTF("ChosunCentennial_ttf.ttf", 18.0f, NULL, io.Fonts->GetGlyphRangesKorean());

	return true;
}

void Editor::BeginFrame()
{
	// ImGui의 새로운 프레임을 선언합니다. 
	// 이때 WndProc에서 쌓인 마우스 휠 정보가 io.MouseWheel로 들어옵니다.
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

void Editor::DrawUI()
{
	DrawControlPanel();
	DrawConsole();
	DrawPropertyPanel();
	DrawStatPanel();
	DrawToolbar();
	DrawSceneManager();

	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

void Editor::Finalize()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

void Editor::SaveEditorConfig()
{
	EditorConfig config;
	OnEditorConfigSaveReady.Broadcast(config);
	SerializeHelper::SaveAsJson(&config, L"editor.ini");
}

void Editor::LoadConfig()
{
	EditorConfig* config = SerializeHelper::LoadFromJson<EditorConfig>(L"editor.ini");

	if (config)
	{
		OnEditorConfigLoaded.Broadcast(*config);
		delete config;
	}
	else
	{
		CreateNewEditorConfig();
	}
}

void Editor::SelectComponent(USceneComponent* component)
{
	if (SelectedComponent)
	{
		SelectedComponent->bIsSelected = false;
		
		if (UPrimitiveComponent* prim = Cast<UPrimitiveComponent>(SelectedComponent))
		{
			TArray<RenderObject*> renderObjs = prim->GetRenderObjects();
			for (auto& renderObj : renderObjs)
			{
				renderObj->bIsDirty = true;
			}
		}
		
		SelectedComponent = nullptr;
		Gizmo::GetInstance().GetController()->AttachTo(nullptr);
	}
	if (component)
	{
		component->bIsSelected = true;

		if (UPrimitiveComponent* prim = Cast<UPrimitiveComponent>(component))
		{
			TArray<RenderObject*> renderObjs = prim->GetRenderObjects();
			for (auto& renderObj : renderObjs)
			{
				renderObj->bIsDirty = true;
			}
		}

		SelectedComponent = component;
		Gizmo::GetInstance().GetController()->AttachTo(component);
	}
}

void Editor::DrawControlPanel()
{
	ControlPanel->Draw(Camera);
}

void Editor::DrawConsole()
{
	bool flag = true;
	Console->Draw("Example: Console", &flag);
}

void Editor::DrawPropertyPanel()
{
	PropertyPanel->Draw(SelectedComponent);
}

void Editor::DrawStatPanel()
{
	StatPanel->Draw();
}

void Editor::DrawToolbar()
{
	Toolbar->Draw();
}

void Editor::DrawSceneManager()
{
	SceneManager->Draw();
}

void Editor::CreateNewEditorConfig()
{
	EditorConfig config;
	config.CameraMoveSpeed = UCameraComponent::GetMainCamera()->MoveSpeed;
	config.CameraRotationSpeed = UCameraComponent::GetMainCamera()->RotateSensitivity;
	config.GridSize = GetRenderer()->gridSize;

	SerializeHelper::SaveAsJson(&config, L"editor.ini");
}
