#include "EngineApp.h"
#include "Component/CameraComponent.h"
#include "Component/AxisComponent.h"
#include "Component/CubeComponent.h"
#include "Component/GizmoComponent.h"
#include "Renderer/Renderer.h"
#include "Renderer/RenderObject.h"
#include "Renderer/TextRenderObject.h"
#include "Renderer/Level.h"
#include "Editor/Editor.h"
#include "Editor/EditorConfig.h"
#include "Editor/Gizmo.h"
#include "Editor/Picker.h"
#include "ImGui/imgui.h"
#include "InputManager.h"
#include "Logger.h"
#include "Object.h"
#include "ObjectFactory.h"
#include "ResourceManager.h"
#include "Scene.h"
#include "TimerManager.h"
#include "World.h"
#include "Viewport.h"

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK EngineApp::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
		return true;

	EngineApp* pApp = reinterpret_cast<EngineApp*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));

	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	case WM_NCCREATE:
	{
		LPCREATESTRUCT pcs = reinterpret_cast<LPCREATESTRUCT>(lParam);
		pApp = reinterpret_cast<EngineApp*>(pcs->lpCreateParams);

		SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pApp));
		return 1;
	}
	case WM_SIZE:
		if (pApp)
		{
			UINT width = LOWORD(lParam);
			UINT height = HIWORD(lParam);
			
			pApp->Viewport->SetViewport(width, height);
		}
		break;
	case WM_SETFOCUS:
		InputManager::GetInstance().hWnd = (hWnd);
		break;

	case WM_KILLFOCUS:
		InputManager::GetInstance().hWnd = NULL;
		break;
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
	return 0;
}

void EngineApp::EnsureUUIDTextBatch()
{
	if (UUIDTextBatch)
		return;

	UUIDTextBatch = GetWorld().AddPermanentSceneComponent<UTextBatch>();
	if (!UUIDTextBatch)
		return;

	UUIDTextBatch->SetRelativeLocation(FVector::Zero());
	UUIDTextBatch->SetRelativeRotation(FRotator());
	UUIDTextBatch->SetRelativeScale3D(FVector::One());

	// UUID와 Debug Line의 렌더링 로직 분리를 위해 약간 수정했습니다.
	if (UUIDTextBatch->GetRenderObjects().size() > 0)
	{
		RenderObject* renderObj = UUIDTextBatch->GetRenderObjects()[0];

		if (renderObj)
		{
			renderObj->bDepthEnabled = false;
			renderObj->Color = FColor(1.f, 1.f, 1.f, 1.f);

			renderObj->ShowFlag = EShowFlag::StaticMesh;
		}
	}
}

void EngineApp::UpdateUUIDTextBatch()
{
	EnsureUUIDTextBatch();
	if (!UUIDTextBatch)
		return;

	const bool bShowUUID = EditorInst->GetConfig()->bShowUUID;
	const bool bShowText = EditorInst->GetConfig()->bShowText;

	static bool bPrevShowUUID = bShowUUID;
	static bool bPrevShowText = bShowText;

	if (!bShowUUID && !bShowText)
	{
		if (bWasShowingUUID)
		{
			UUIDTextBatch->Clear();
			UUIDSnapshot.clear();
			bWasShowingUUID = false;
		}
		UUIDTextBatch->PrepareForRender();
		bPrevShowUUID = bShowUUID;
		bPrevShowText = bShowText;
		return;
	}

	// 현재 프레임 스냅샷 빌드
	TArray<FUUIDSnapshot> NewSnapshot;
	if (UScene* activeScene = GetWorld().GetActiveScene())
	{
		for (USceneComponent* s : activeScene->SceneComponents)
		{
			if (!s || s == UUIDTextBatch) continue;
			UPrimitiveComponent* Primitive = Cast<UPrimitiveComponent>(s);
			if (!Primitive) continue;

			const FBoundingBox Bbox = Primitive->GetBoundingBox();
			FVector Position = Primitive->GetRelativeLocation();
			Position.z = Bbox.MaxZ;

			FUUIDSnapshot snap;
			snap.UUID      = s->UUID;
			snap.Position  = Position;
			snap.bIsVisible = s->bIsVisible;
			snap.Text = Primitive->GetText();
			NewSnapshot.push_back(snap);
		}
	}

	// 이전 스냅샷과 비교
	bool bDirty = !bWasShowingUUID ||
		NewSnapshot.size() != UUIDSnapshot.size() ||
		bShowUUID != bPrevShowUUID ||
		bShowText != bPrevShowText;
	
	if (!bDirty)
	{
		for (size_t i = 0; i < NewSnapshot.size(); ++i)
		{
			const FUUIDSnapshot& A = NewSnapshot[i];
			const FUUIDSnapshot& B = UUIDSnapshot[i];
			if (A.UUID != B.UUID ||
				A.bIsVisible != B.bIsVisible ||
				A.Text != B.Text ||
				A.Position.x != B.Position.x ||
				A.Position.y != B.Position.y ||
				A.Position.z != B.Position.z)
			{
				bDirty = true;
				break;
			}
		}
	}

	if (bDirty)
	{
		UUIDTextBatch->Clear();
		for (const FUUIDSnapshot& Snap : NewSnapshot)
		{
			if (!Snap.bIsVisible) continue;

			FString DisplayString = "";

			if (bShowText && !Snap.Text.empty())
				DisplayString = Snap.Text;

			if (bShowUUID)
			{
				if (!DisplayString.empty()) DisplayString += "\n";
				DisplayString += "UUID: " + std::to_string(Snap.UUID);
			}

			if (!DisplayString.empty())
			{
				UUIDTextBatch->Submit(
					DisplayString,
					FColor(1.f, 1.f, 1.f, 1.f),
					0.8f,
					Snap.Position + FVector(0, 0, 1.5f),
					FRotator(),
					FVector::One()
				);
			}
		}
		UUIDSnapshot = NewSnapshot;
		bWasShowingUUID = true;

		bPrevShowUUID = bShowUUID;
		bPrevShowText = bShowText;
	}

	UUIDTextBatch->PrepareForRender();
}

EngineApp::EngineApp()
{
	Renderer = new URenderer();
	EditorInst = new Editor();
	Viewport = new FViewport(0, 0, 1920, 1080);
}

EngineApp::~EngineApp()
{
	delete Viewport;
	delete Picker;
	delete EditorInst;
	delete Renderer;
}

bool EngineApp::Initialize(HINSTANCE hInstance)
{
	CreateEngineWindow();
	Renderer->Create(HWnd);
	EditorInst->Initialize(HWnd, Renderer->Device.Get(), Renderer->DeviceContext.Get());

	// Init ResoureManager
	D3D11_INPUT_ELEMENT_DESC layout[] = {
	{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
	 D3D11_INPUT_PER_VERTEX_DATA, 0},
	{"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12,
	 D3D11_INPUT_PER_VERTEX_DATA, 0},
	};
	D3D11_INPUT_ELEMENT_DESC FontLayout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,    0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};
	ResourceManager::GetInstance()->Initialize(Renderer->Device.Get());
	ResourceManager::GetInstance()->CreateMaterial(L"Shader/ShaderW0.hlsl", L"Shader/ShaderW0.hlsl", Renderer->Device.Get(), layout, 2);
	ResourceManager::GetInstance()->CreateMaterial(L"Shader/ShaderInfiniteGrid.hlsl", L"Shader/ShaderInfiniteGrid.hlsl", Renderer->Device.Get(), nullptr, 0);
	ResourceManager::GetInstance()->CreateMaterial(L"Shader/ShaderBatchGrid.hlsl", L"Shader/ShaderBatchGrid.hlsl", Renderer->Device.Get(), layout, 2);
	ResourceManager::GetInstance()->CreateMaterial(L"Shader/ShaderFont.hlsl", L"Shader/ShaderFont.hlsl", Renderer->Device.Get(), FontLayout, ARRAYSIZE(FontLayout));
	ResourceManager::GetInstance()->CreateMaterial(L"Shader/ShaderSubUV.hlsl", L"Shader/ShaderSubUV.hlsl", Renderer->Device.Get(), FontLayout, ARRAYSIZE(FontLayout));
	ResourceManager::GetInstance()->AddCubeMesh(Renderer->Device.Get());
	ResourceManager::GetInstance()->AddSphereMesh(Renderer->Device.Get());
	ResourceManager::GetInstance()->AddTriangleMesh(Renderer->Device.Get());
	ResourceManager::GetInstance()->AddPlaneMesh(Renderer->Device.Get());
	ResourceManager::GetInstance()->AddGizmoTranslationMesh(Renderer->Device.Get());
	ResourceManager::GetInstance()->AddGizmoRotationMesh(Renderer->Device.Get());
	ResourceManager::GetInstance()->AddGizmoScaleMesh(Renderer->Device.Get());
	ResourceManager::GetInstance()->AddAxisMesh(Renderer->Device.Get());
	ResourceManager::GetInstance()->AddLineMesh(Renderer->Device.Get());
	ResourceManager::GetInstance()->AddParticleSubUVMesh(Renderer->Device.Get());

	InputManager::GetInstance().hWnd = HWnd;
	// Init Camera
	auto Camera = Cast<UCameraComponent>(GetWorld().AddPermanentSceneComponent<UCameraComponent>());
	Camera->SetRelativeLocation(FVector(-20.f, -20.f, 20));
	Camera->SetRelativeRotation(FRotator(0, 45.0f, 45.0f));
	Renderer->SetRenderCamera(Camera);
	EditorInst->SetCamera(Camera);
	EditorInst->SetRenderer(Renderer);
	
	Gizmo::GetInstance().CreateGizmoController();

	RECT Rect;
	if (GetClientRect(HWnd, &Rect))
	{
		ProcessOnResizeCallback(Rect.right - Rect.left, Rect.bottom - Rect.top);
	}

	//Init Picker
	Picker = Cast<UPicker>(FObjectFactory::ConstructObject(UPicker::GetClass()));
	Picker->SetEditor(EditorInst);
	Picker->SetCamera(Camera);

	//Init World & Scene
	GetWorld().InjectRenderer(Renderer);
	GetWorld().NewScene();

	// Init Timer
	TimerManager::GetInstance().CreateGlobalTimer();

	// Texture Atlas
	GetWorld().AddPermanentSceneComponent<UTextBatch>();

	EditorInst->LoadConfig();

	FViewport::OnResizeDelegate.Broadcast(Viewport->Width, Viewport->Height);

	return true;
}

void EngineApp::Run()
{
	Timer* globalTimer = TimerManager::GetInstance().GetGlobalTimer();
	globalTimer->Reset();

	bool bIsExit = false;
	while (bIsExit == false)
	{
		MSG msg;
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);

			if (msg.message == WM_QUIT)
			{
				bIsExit = true;
				break;
			}
		}

		TimerManager::GetInstance().Tick();
		InputManager::GetInstance().Update();

		EditorInst->BeginFrame();

		float TempDelta = globalTimer->GetDeltaTime();

		ImGuiIO& io = ImGui::GetIO();

		FVector Mouse = InputManager::GetInstance().MousePos;
		
		if (!io.WantCaptureKeyboard)
		{
			if (InputManager::GetInstance().IsKeyDown('1')) Renderer->SetViewMode(0);
			if (InputManager::GetInstance().IsKeyDown('2')) Renderer->SetViewMode(1);

			if (!InputManager::GetInstance().IsKeyHold(VK_RBUTTON))
			{
				UGizmoComponent* GizmoController = Gizmo::GetInstance().GetController();
				if (GizmoController)
				{
					if (InputManager::GetInstance().IsKeyDown('W')) GizmoController->SetControlStrategy(GizmoControllerType::Translation);
					else if (InputManager::GetInstance().IsKeyDown('E')) GizmoController->SetControlStrategy(GizmoControllerType::Rotation);
					else if (InputManager::GetInstance().IsKeyDown('R')) GizmoController->SetControlStrategy(GizmoControllerType::Scale);
					else if (InputManager::GetInstance().IsKeyDown(VK_SPACE))
					{
						GizmoControllerType NextType = static_cast<GizmoControllerType>((static_cast<int32>(GizmoController->GetControlStrategyType()) + 1) % static_cast<int32>(GizmoControllerType::End));
						GizmoController->SetControlStrategy(NextType);
					}
				}
			}
		}

		if (!io.WantCaptureMouse && InputManager::GetInstance().IsKeyDown(VK_LBUTTON))
		{
			Picker->Pick(Mouse.x, Mouse.y, GetWorld().GetActiveScene());
		}

		// Update Game World
		GetWorld().Update(TempDelta);

		//Render
		GetWorld().OnBeforeRender();
		UpdateUUIDTextBatch();

		Renderer->Prepare();

		ResourceManager* RM = ResourceManager::GetInstance();
		Renderer->RenderGrid(RM->GetMaterial(L"Shader/ShaderInfiniteGrid.hlsl").VertexShader.Get(), RM->GetMaterial(L"Shader/ShaderInfiniteGrid.hlsl").PixelShader.Get());


		Renderer->Render();
		EditorInst->DrawUI();

		Renderer->SwapBuffer();
	}
}

void EngineApp::Finalize()
{
	if (EditorInst)
	{
		EditorInst->Finalize();
	}

	if (Renderer)
	{
		Renderer->Release();
	}

	if (HWnd)
	{
		ReleaseEngineWindow();
	}
	ResourceManager::GetInstance()->Release();
}

void EngineApp::CreateEngineWindow()
{
	WCHAR windowClass[] = L"JungleWindowClass";
	WCHAR title[] = L"Custom Engine";
	WNDCLASSW wndClass = { 0, WndProc, 0, 0, 0, 0, 0, 0, 0, windowClass };

	RegisterClass(&wndClass);

	HWnd = CreateWindowExW(0, windowClass, title,
		WS_POPUP | WS_VISIBLE | WS_OVERLAPPEDWINDOW,
		Viewport->X, Viewport->Y, Viewport->Width, Viewport->Height, nullptr,
		nullptr, nullptr, this);//lpParam에 this 넣어서 WndProc에서 접근 가능하도록
}

void EngineApp::ReleaseEngineWindow()
{
	if (HWnd)
	{
		DestroyWindow(HWnd);
		HWnd = nullptr;
	}
}

void EngineApp::ProcessOnResizeCallback(int width, int height)
{
	for (auto& callback : OnResizeCallback)
	{
		callback(width, height);
	}
}

