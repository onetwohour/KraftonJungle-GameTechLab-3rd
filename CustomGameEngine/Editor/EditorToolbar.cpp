#include "EditorToolbar.h"
#include "Gizmo.h"
#include "Component/GizmoComponent.h"
#include "Editor/Gizmo/GizmoRotationControlStrategy.h"
#include "ImGui/imgui.h"

EditorToolbar::EditorToolbar()
{
}

EditorToolbar::~EditorToolbar()
{
}

void EditorToolbar::Draw()
{
	UGizmoComponent* gizmoController = Gizmo::GetInstance().GetController();

	ImGui::Begin("Toolbar");

	bool bLocalSpace = gizmoController->bLocalSpace;
	bool bScaleMode = gizmoController->GetControlStrategyType() == GizmoControllerType::Scale;
	if (!bLocalSpace && !bScaleMode ? ImGui::Button("World") : ImGui::Button("Local"))
	{
		if (gizmoController->GetControlStrategyType() != GizmoControllerType::Scale)
		{
			gizmoController->bLocalSpace = !bLocalSpace;
		}
	}


	if (gizmoController->GetControlStrategyType() == GizmoControllerType::Rotation)
	{
		GizmoRotationControlStrategy* rotationStrategy = dynamic_cast<GizmoRotationControlStrategy*>(gizmoController->GetControlStrategy());
		bool bSnapping = rotationStrategy->bEnableSnap;
		ImGui::SameLine();
		if (!bSnapping ? ImGui::Button("Enable Snapping") : ImGui::Button("Disable Snapping"))
		{
			rotationStrategy->bEnableSnap = !bSnapping;
		}
	}


	if (ImGui::Button("Translate (W)"))
	{
		Gizmo::GetInstance().GetController()->SetControlStrategy(GizmoControllerType::Translation);
	}
	ImGui::SameLine();
	if (ImGui::Button("Rotate (E)"))
	{
		Gizmo::GetInstance().GetController()->SetControlStrategy(GizmoControllerType::Rotation);
	}
	ImGui::SameLine();
	if (ImGui::Button("Scale (R)"))
	{
		Gizmo::GetInstance().GetController()->SetControlStrategy(GizmoControllerType::Scale);
	}
	ImGui::End();
}