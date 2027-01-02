#pragma once

#include <SurfMath.h>

#include <cstdint>

struct CameraInfo_s;

namespace GameStats
{
	void UpdateCamera(const CameraInfo_s* Camera, const double3& Origin);
	void UpdatePrimCount(uint32_t PrimCount);
	
	void DrawGameStatsWindow(bool* Open);
}