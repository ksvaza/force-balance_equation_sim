@echo off
setlocal
set PRESET=Debug
if /I "%~1"=="Release" set PRESET=Release

set PATH=C:\msys64\mingw64\bin;%PATH%
cd /d "%~dp0"

cmake --preset %PRESET% || exit /b 1
cmake --build --preset %PRESET% || exit /b 1

cd build\%PRESET%

pause
sim.exe
