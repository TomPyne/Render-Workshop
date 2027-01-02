#include "GameMain.h"

#include <Core/WindowsPlatform.h>
#include <Shared/CommandLine/CommandLine.h>
#include <Shared/FileUtils/PathUtils.h>
#include <Shared/StringUtils/StringUtils.h>

int main(int argc, char* argv[])
{
	CommandLine_s::Parse(argc, argv);

	Path_s::SetDefaultProject(NarrowToWide(SURF_GAME_NAME));

	GApp = new GameMain_c();

	const int ExitCode = WindowsPlatformMain(SURF_GAME_NAME, 1280, 720);

	delete GApp;
	return ExitCode;
}
