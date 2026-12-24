# Game template

A minimal game built on Render-Workshop, with its own level, mesh asset and material shader.

1. Copy this folder somewhere outside Render-Workshop and run `git init` in it.
2. Add the engine:
   ```
   git submodule add https://github.com/TomPyne/Render-Workshop Engine
   git submodule update --init --recursive
   ```
3. Rename the game by changing `project(MyGame)` in `CMakeLists.txt`.
4. Build:
   ```
   cmake --preset dx12
   cmake --build --preset dx12-debug
   ```
   Or run `BuildProject.bat` to do both, or `OpenProject.bat` to open the solution. `CleanProject.bat` deletes `build`.

To work on the engine and game together, build against another checkout with
`cmake --preset dx12 -DSURF_ENGINE_DIR=D:/Git/Render-Workshop`.

Paths:
- `AssetPath_s(L"...")`, `ShaderPath_s(L"...")` and `%ASSETS%` look in this game.
- `Game/Assets/...` in asset files, and `#include "Game/Shaders/..."` in shaders, look in the engine.

Run with `-windowed` for a window, or `-editor` for the scene editor.
