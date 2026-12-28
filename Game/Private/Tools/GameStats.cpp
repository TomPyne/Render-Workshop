#include "Tools/GameStats.h"

#include "Rendering/CameraInfo.h"

#include <RenderImGui/imgui/imgui.h>
#include <SurfMath.h>

namespace GameStats
{
struct
{
	bool HasCamera = false;
	double3 CamPos = {};
	double3 Origin = {};
	float3 CamForward = {};

	uint32_t NumPrimitives = 0;
} G;

void UpdateCamera(const CameraInfo_s* Camera, const double3& Origin)
{
	if (!Camera)
	{
		G.HasCamera = false;
		return;
	}

	G.HasCamera = true;
	G.CamPos = Origin + double3(Camera->Position);
	G.Origin = Origin;
	G.CamForward = Camera->Forward;
}

void UpdatePrimCount(uint32_t PrimCount)
{
	G.NumPrimitives = PrimCount;
}

void DrawGameStatsWindow(bool* Open)
{
	ImGui::SetNextWindowBgAlpha(0.7f);
	if (ImGui::Begin("Game", Open, ImGuiWindowFlags_AlwaysAutoResize))
	{
		if (G.HasCamera)
		{
			ImGui::Text("Cam Pos: %.1f, %.1f, %.1f", G.CamPos.x, G.CamPos.y, G.CamPos.z);
			ImGui::Text("Cam Dir: %.1f, %.1f, %.1f", G.CamForward.x, G.CamForward.y, G.CamForward.z);
			ImGui::Text("Origin: %.1f, %.1f, %.1f", G.Origin.x, G.Origin.y, G.Origin.z);
		}

		ImGui::Text("Prims Drawn: %d", G.NumPrimitives);
	}
	ImGui::End();
}
}