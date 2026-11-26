#include "raylib.h"
#include "view.h"

namespace Mines {
    int runMinesweeper() {

        SetTargetFPS(60);
        {
            View view;
            InitWindow(view.windowW(), view.windowH(), "Raysweeper");
        }
        return 0;
    }
}

int main(void)
{
    InitWindow(800, 450, "raylib example - basic window");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}