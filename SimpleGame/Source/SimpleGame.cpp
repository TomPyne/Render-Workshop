#include "SimpleGameApp.h"

#include <Core/WindowsPlatform.h>
#include <Shared/CommandLine/CommandLine.h>
#include <Shared/FileUtils/PathUtils.h>

int main(int argc, char* argv[])
{
	CommandLine_s::Parse(argc, argv);

	Path_s::SetDefaultProject(L"SimpleGame");

    GApp = new SimpleGameApp_c();

    const int ExitCode = WindowsPlatformMain("Simple Game", 1280, 800);

    delete GApp;
    return ExitCode;
}