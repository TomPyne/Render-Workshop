@echo off
cd /d "%~dp0"

cmake --preset dx12 || exit /b 1
cmake --open build/dx12
