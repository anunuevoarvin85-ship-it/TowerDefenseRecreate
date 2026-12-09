#include "Game.hpp"
#include "raylib.h"

int main() {
    ChangeDirectory(GetApplicationDirectory());
    if (!DirectoryExists("Assets")) ChangeDirectory("..");

    TraceLog(LOG_WARNING, "CWD: %s", GetWorkingDirectory());
    TraceLog(LOG_WARNING, "Assets exists: %d", DirectoryExists("Assets"));

    Game game;
    game.Run();
    return 0;
}