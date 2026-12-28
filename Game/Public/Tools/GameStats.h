#pragma once

#include <SurfMath.h>

#include <cstdint>

struct CameraInfo_s;

namespace GameStats
{
	// Origin is the Space's, to show the camera's true position
	void UpdateCamera(const CameraInfo_s* Camera, const double3& Origin);
	void UpdatePrimCount(uint32_t PrimCount);
	
	void DrawGameStatsWindow(bool* Open);
}