#include "EngineTypes.h"
#include "EditorControlPanel.h"
#include "Editor.h"
#include "Component/CameraComponent.h"
#include "Component/PrimitiveComponent.h"
#include "Renderer/Renderer.h"
#include "Renderer/RenderObject.h"
#include "PrimitiveFactory.h"
#include "TimerManager.h"
#include "World.h"
#include "Math/Vector.h"
#include "Math/Rotator.h"
#include "ImGui/imgui.h"
#include "EditorConfig.h"

static EPrimitiveType primitiveType = EPrimitiveType::Triangle;
static int spawnCount = 0;
static char sceneName[128] = "Default";
static bool orthogonal = false;
static float fov = 45.0f;
static FVector cameraLocation = { 0.0f, 0.0f, 0.0f };
static FVector cameraRotation = { 0.0f, 0.0f, 0.0f };

static float frameCount = 0;
static float elapsedTime = 0.0f;
static float displayFPS = 0.0f;
static float frameMilliseconds = 0.0f;
const float fpsUpdateInterval = 0.5f; // 초 단위

EditorControlPanel::EditorControlPanel(Editor* parent) : editor(parent)
{
}

EditorControlPanel::~EditorControlPanel()
{
}

void UpdateFPS(float deltaTime)
{
	frameCount++;
	elapsedTime += deltaTime;

	if (elapsedTime >= fpsUpdateInterval)
	{
		displayFPS = frameCount / elapsedTime;
		frameMilliseconds = TimerManager::GetInstance().GetGlobalDeltaTime() * 1000;

		frameCount = 0;
		elapsedTime = 0.0f;
	}
}

void EditorControlPanel::Draw(UCameraComponent* camera)
{
	UpdateFPS(TimerManager::GetInstance().GetGlobalDeltaTime());

	ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(400, 400), ImGuiCond_FirstUseEver);

	ImGui::Begin("Jungle Control Panel");
	ImGui::Text("Hello Jungle World!");
	ImGui::Text("FPS %.0f (%.2f ms)",
		displayFPS,
		frameMilliseconds);
	ImGui::Separator();

	if (ImGui::Combo("Primitive", (int*)&primitiveType, "Sphere\0Cube\0Triangle\0Plane\0ParticleSubUV\0"))
	{
		// TODO: Change primitive type to spawn.
	}
	if (ImGui::Button("Spawn"))
	{
		for (int i = 0; i < spawnCount; i++)
		{
			// TODO: Apply primitive type to spawn
			auto p = PrimitiveFactory::AddPrimitive(primitiveType);
		}
	}
	ImGui::SameLine();
	ImGui::DragInt("Number of spawn", &spawnCount);
	ImGui::SameLine();
	ImGui::Separator();

	ImGui::InputText("Scene Name", sceneName, 128);
	if (ImGui::Button("New Scene"))
	{
		editor->SelectComponent(nullptr);
		GetWorld().NewScene();
	}
	if (ImGui::Button("Save Scene"))
	{
		GetWorld().SaveScene(sceneName);
	}
	if (ImGui::Button("Load Scene"))
	{
		editor->SelectComponent(nullptr);
		GetWorld().LoadScene();
	}
	ImGui::Separator();

	ImGui::Checkbox("Orthographic", &camera->IsOrthographic);
	ImGui::DragFloat("FOV", &camera->Fov);

	FVector camPosition = camera->GetRelativeLocation();
	FRotator camRotation = camera->GetRelativeRotation();
	ImGui::DragFloat3("Camera Location", &camPosition.x, 0.1f);
	ImGui::DragFloat3("Camera Rotation", &camRotation.Roll, 0.1f);
	camera->SetRelativeLocation(camPosition);
	camera->SetRelativeRotation(camRotation);

	float moveSpeed = camera->MoveSpeed;
	float rotateSensitivity = camera->RotateSensitivity;

	ImGui::DragFloat("Camera Speed", &camera->MoveSpeed, 0.1f);
	ImGui::DragFloat("Camera Rotation", &camera->RotateSensitivity, 0.1f);
	ImGui::Checkbox("Show Text", &editor->GetConfig()->bShowText);
	ImGui::Checkbox("Show UUID", &editor->GetConfig()->bShowUUID);

	ImGui::Separator();

	if (ImGui::CollapsingHeader("View Mode", ImGuiTreeNodeFlags_DefaultOpen))
	{
		int CurrentMode = editor->GetRenderer()->GetViewMode();
		bool bLit = (CurrentMode == 0);
		bool bUnlit = (CurrentMode == 1);
		bool bWireframe = (CurrentMode == 2);
		bool bNormals = (CurrentMode == 3);
		bool bDepth = (CurrentMode == 4);

		if (ImGui::Checkbox("Lit Mode (1)", &bLit))
		{
			if (bLit) editor->GetRenderer()->SetViewMode(0);
		}
		ImGui::SameLine();

		if (ImGui::Checkbox("Unlit Mode (2)", &bUnlit))
		{
			if (bUnlit) editor->GetRenderer()->SetViewMode(1);
		}  

		if (ImGui::Checkbox("Wireframe Mode (3)", &bWireframe))
		{
			if (bWireframe) editor->GetRenderer()->SetViewMode(2);
		}

		if (ImGui::Checkbox("Normals Mode (4)", &bNormals))
		{
			if (bNormals) editor->GetRenderer()->SetViewMode(3);
		}

		if (ImGui::Checkbox("Depth Mode (5)", &bDepth))
		{
			if (bDepth) editor->GetRenderer()->SetViewMode(4);
		}

		if (moveSpeed != camera->MoveSpeed || rotateSensitivity != camera->RotateSensitivity)
		{
			editor->SaveEditorConfig();
		}
	}
	
	ImGui::Separator();

	if (ImGui::CollapsingHeader("Rendering Filters", ImGuiTreeNodeFlags_DefaultOpen))
	{
		uint32* Flags = editor->GetRenderer()->GetShowFlagsPtr();

		ImGui::CheckboxFlags("Static Meshes", Flags, (uint32)EShowFlag::StaticMesh);
		ImGui::CheckboxFlags("Gizmos", Flags, (uint32)EShowFlag::Gizmo);
		ImGui::CheckboxFlags("Grid", Flags, (uint32)EShowFlag::Grid);
		ImGui::CheckboxFlags("World Axis", Flags, (uint32)EShowFlag::Axis);
		ImGui::CheckboxFlags("Camera Icons", Flags, (uint32)EShowFlag::Camera);  
		ImGui::CheckboxFlags("Debug Lines", Flags, (uint32)EShowFlag::Debug);

		if (ImGui::Button("Reset All Filters")) *Flags = (uint32)EShowFlag::All;


	}

	if (ImGui::CollapsingHeader("Grid Setting", ImGuiTreeNodeFlags_DefaultOpen))
	{
		float gridSize = editor->GetRenderer()->gridSize;

		ImGui::DragFloat("Grid Size", &editor->GetRenderer()->gridSize, 0.1f, 5.0f, 50.0f);

		if (gridSize != editor->GetRenderer()->gridSize)
		{
			editor->SaveEditorConfig();
		}
	}

	ImGui::End();
}
