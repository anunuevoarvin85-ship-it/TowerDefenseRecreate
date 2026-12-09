#include "Game.hpp"
#include "raylib.h"

int main() {
    const char* applicationDirectory = GetApplicationDirectory();
    ChangeDirectory(applicationDirectory);
    if (!DirectoryExists("assets")) ChangeDirectory("..");

    TraceLog(LOG_INFO, "CWD: %s", GetWorkingDirectory());
    if (!DirectoryExists("assets"))
        TraceLog(LOG_WARNING, "Asset folder not found beside executable or in its parent folder");

    Game game;
    game.Run();
    return 0;
}