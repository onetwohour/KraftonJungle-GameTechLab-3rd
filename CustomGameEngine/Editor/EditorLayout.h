#pragma once
#include "ImGui/imgui.h"
#include "ImGui/imgui_internal.h"

struct EditorPanelRect
{
    ImVec2 Pos;
    ImVec2 Size;
};

struct EditorLayout
{
    EditorPanelRect Toolbar;
    EditorPanelRect SceneManager;
    EditorPanelRect ControlPanel;
    EditorPanelRect PropertyPanel;
    EditorPanelRect Console;
    EditorPanelRect StatPanel;
};

inline float ClampFloat(float value, float minValue, float maxValue)
{
    if (value < minValue)
        return minValue;
    if (value > maxValue)
        return maxValue;
    return value;
}

inline EditorLayout GetEditorLayout()
{
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    const ImVec2 workPos = vp->WorkPos;
    const ImVec2 workSize = vp->WorkSize;

    const ImVec2 rootPos = workPos;
    const ImVec2 rootSize = workSize;

    const float gap = 0.0f;
    const float topEmptyH = 0.0f;

    const float consoleH = ClampFloat(rootSize.y * 0.28f, 180.0f, 320.0f);
    const float toolbarH = ClampFloat(rootSize.y * 0.06f, 36.0f, 64.0f);
    const float leftW = rootSize.x * 0.22f;
    const float rightW = rootSize.x * 0.24f;
    const float statsH = ClampFloat(rootSize.y * 0.10f, 90.0f, 140.0f);

    // 본문 영역
    const float bodyY = rootPos.y + topEmptyH;
    const float bodyH = rootSize.y - topEmptyH - consoleH - gap;

    // 왼쪽 컬럼: Stat -> SceneManager
    const float sceneManagerH = bodyH - statsH - gap;

    // 오른쪽 컬럼: Property -> Control -> Toolbar
    const float rightRemainH = bodyH - toolbarH - gap * 2.0f;
    const float propertyH = rightRemainH * 0.3f;
    const float controlPanelH = rightRemainH - propertyH;

    EditorLayout layout{};

    // 왼쪽
    layout.StatPanel = {
        ImVec2(rootPos.x, bodyY),
        ImVec2(leftW, statsH)
    };

    layout.SceneManager = {
        ImVec2(rootPos.x, bodyY + statsH + gap),
        ImVec2(leftW, sceneManagerH)
    };

    // 오른쪽
    layout.PropertyPanel = {
        ImVec2(rootPos.x + rootSize.x - rightW, bodyY),
        ImVec2(rightW, propertyH)
    };

    layout.ControlPanel = {
        ImVec2(rootPos.x + rootSize.x - rightW, bodyY + propertyH + gap),
        ImVec2(rightW, controlPanelH)
    };

    layout.Toolbar = {
        ImVec2(rootPos.x + rootSize.x - rightW, bodyY + propertyH + gap + controlPanelH + gap),
        ImVec2(rightW, toolbarH)
    };

    // 아래 콘솔
    layout.Console = {
        ImVec2(rootPos.x, rootPos.y + rootSize.y - consoleH),
        ImVec2(rootSize.x, consoleH)
    };

    return layout;
}

inline ImGuiWindowFlags ApplyFixedWindow(const EditorPanelRect& rect, ImGuiWindowFlags extraFlags = 0)
{
    const ImGuiViewport* vp = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(rect.Pos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(rect.Size, ImGuiCond_Always);

    return ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoSavedSettings |
        extraFlags;
}