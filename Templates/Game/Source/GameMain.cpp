#include "GameMain.h"

#include "Materials/StripeMaterial.h"

#include <Assets/MaterialManager.h>
#include <RenderImGui/imgui/imgui.h>
#include <Shared/FileUtils/PathUtils.h>
#include <Space/Space.h>

void GameMain_c::RegisterClasses()
{
	GameApp_c::RegisterClasses();

	MaterialManager::RegisterMaterialShaderClass<StripeMaterialShader_c>(L"StripeMaterialShader");
}

void GameMain_c::Load()
{
	GameApp_c::Load();

	Space->LoadLevel(AssetPath_s(L"Levels/Main.hp_lvl"));
}

void GameMain_c::ImGuiUpdate()
{
	GameApp_c::ImGuiUpdate();

	if (ImGui::BeginMainMenuBar())
	{
		DrawViewModeMenu();
		DrawEditorMenu();
		ImGui::EndMainMenuBar();
	}

	DrawEditorWindows();
}
