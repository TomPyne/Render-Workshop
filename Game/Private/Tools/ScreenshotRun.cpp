#include "Tools/ScreenshotRun.h"

#include "Assets/TextureManager.h"
#include "Object/CameraComponent.h"
#include "Object/DebugCameraObject.h"
#include "Space/Space.h"

#include <Render/Render.h>
#include <Shared/CommandLine/CommandLine.h>
#include <Shared/Logging/Logging.h>
#include <SurfMath.h>

#include <charconv>
#include <cmath>
#include <string>
#include <string_view>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>

static CommandLineValue_c<std::string> OutputFile("screenshot", "", "Save a PNG of the game to this file, then exit");
static CommandLineValue_c<std::string> CameraPosition("camerapos", "", "Screenshot camera position in metres, as x,y,z");
static CommandLineValue_c<std::string> CameraTarget("cameratarget", "", "Point the screenshot camera looks at in metres, as x,y,z");
static CommandLineValue_c<int> FrameCount("screenshotframes", 120, "Frames to draw before the screenshot"); // Placeholder
static CommandLineSwitch_c ShowUI("screenshotui", "Include the UI and debug drawing in the screenshot");

static constexpr float MaxPitchDegrees = 85.0f;

static bool ParsePosition(std::string_view Text, double3& OutPosition)
{
	double Values[3] = {};
	const char* Current = Text.data();
	const char* const End = Text.data() + Text.size();
	for (int Index = 0; Index < 3; Index++)
	{
		if (Index > 0)
		{
			if (Current == End || *Current != ',')
				return false;
			Current++;
		}

		const std::from_chars_result Result = std::from_chars(Current, End, Values[Index]);
		if (Result.ec != std::errc() || !std::isfinite(Values[Index]))
			return false;
		Current = Result.ptr;
	}

	OutPosition = double3(Values[0], Values[1], Values[2]);
	return Current == End;
}

bool ScreenshotRun_c::IsRequested()
{
	return OutputFile.IsSet();
}

bool ScreenshotRun_c::ShowsUI() const
{
	return ShowUI.Get();
}

bool ScreenshotRun_c::PlaceCamera(Space_c& Space, DebugCameraObject_c& Camera) const
{
	if (!CameraPosition.IsSet() && !CameraTarget.IsSet())
		return true;

	double3 Position = Space.ToTruePosition(Camera.GetTransform().GetPosition());
	if (CameraPosition.IsSet() && !ParsePosition(CameraPosition.Get(), Position))
	{
		LOGWARNING("[Screenshot] -camerapos must be x,y,z, not '%s'", CameraPosition.Get().c_str());
		return false;
	}

	if (CameraTarget.IsSet())
	{
		double3 Target;
		if (!ParsePosition(CameraTarget.Get(), Target))
		{
			LOGWARNING("[Screenshot] -cameratarget must be x,y,z, not '%s'", CameraTarget.Get().c_str());
			return false;
		}

		const float3 Offset = float3(Target - Position);
		const float Distance = Length(Offset);
		if (Distance <= 0.0f)
		{
			LOGWARNING("[Screenshot] -cameratarget must differ from the camera position");
			return false;
		}

		const float MaxPitch = ConvertToRadians(MaxPitchDegrees);
		const float Pitch = Clamp(-std::asin(Clamp(Offset.y / Distance, -1.0f, 1.0f)), -MaxPitch, MaxPitch);
		const float Yaw = std::atan2(Offset.x, Offset.z);
		Camera.SetRotation(float3(Pitch, Yaw, 0.0f));
	}

	Camera.SetPosition(Space.ToDrawnPosition(Position));

	for (CameraComponent_c* Component : Camera.GetComponents<CameraComponent_c>())
	{
		if (Space.GetCamera() != Component)
		{
			Space.PopCameraComponent(Component);
			Space.PushCameraComponent(Component);
		}
	}

	return true;
}

void ScreenshotRun_c::BeginFrame()
{
	TextureManager::WaitForLoads();
	Frame++;
}

bool ScreenshotRun_c::IsLastFrame() const
{
	return Frame >= FrameCount.Get();
}

bool ScreenshotRun_c::Save(rl::Texture_t Texture, rl::ResourceTransitionState State) const
{
	rl::TextureReadback Readback;
	if (!rl::ReadTextureAndStall(Texture, State, Readback))
	{
		LOGWARNING("[Screenshot] Could not read the frame back with %s", rl::Render_ApiId());
		return false;
	}

	constexpr int Channels = 4;
	for (size_t Alpha = Channels - 1; Alpha < Readback.Data.size(); Alpha += Channels)
	{
		Readback.Data[Alpha] = 255;
	}

	const std::string& File = OutputFile.Get();
	if (!stbi_write_png(File.c_str(), static_cast<int>(Readback.Width), static_cast<int>(Readback.Height), Channels, Readback.Data.data(), static_cast<int>(Readback.RowPitch)))
	{
		LOGWARNING("[Screenshot] Could not write '%s'", File.c_str());
		return false;
	}

	LOGINFO("[Screenshot] Saved %ux%u to '%s'", Readback.Width, Readback.Height, File.c_str());
	return true;
}
