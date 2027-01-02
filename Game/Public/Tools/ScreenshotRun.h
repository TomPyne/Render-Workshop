#pragma once

#include <Render/RenderTypes.h>

#include <cstdint>

class DebugCameraObject_c;
class Space_c;

class ScreenshotRun_c
{
public:
	static constexpr float StepSeconds = 1.0f / 60.0f; // Placeholder

	static bool IsRequested();

	bool ShowsUI() const;

	bool PlaceCamera(Space_c& Space, DebugCameraObject_c& Camera) const;

	void BeginFrame();
	bool IsLastFrame() const;
	bool Save(rl::Texture_t Texture, rl::ResourceTransitionState State) const;

private:
	int Frame = 0;
};
