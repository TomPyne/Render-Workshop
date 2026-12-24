#pragma once

#include <Core/GameApp.h>

class GameMain_c : public GameApp_c
{
public:
	// Begin GameApp_c interface
	virtual void RegisterClasses() override;
	virtual void Load() override;
	virtual void ImGuiUpdate() override;
	// End GameApp_c interface
};
