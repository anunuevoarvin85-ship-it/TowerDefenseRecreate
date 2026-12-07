
@echo off
setlocal EnableDelayedExpansion
title Tower Defense Builder

cd /d "C:\Users\anonu\OneDrive\Pictures\Desktop\TowerDefense.yanyan-main"

echo ================================
echo    BUILDING TOWER DEFENSE GAME
echo ================================

set "SOURCES="

echo Searching all C++ files...

for /r %%f in (*.cpp) do (
    set "SOURCES=!SOURCES! "%%f""
    echo Found: %%f
)

if not defined SOURCES (
    echo ERROR: No CPP files found!
    pause
    exit /b 1
)

echo.
echo Compiling all source files...

g++ !SOURCES! -o TowerDefense.exe -std=c++17 -O2 -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm

if errorlevel 1 (
    echo.
    echo BUILD FAILED!
    pause
    exit /b 1
)

echo.
echo ================================
echo BUILD SUCCESSFUL!
echo ================================

echo.
echo Starting Tower Defense...
start "" "%CD%\TowerDefense.exe"

pause
