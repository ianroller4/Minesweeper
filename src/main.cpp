#include "raylib.h"
#include "view.h"

namespace Mines {
    int runMinesweeper() {

        SetTargetFPS(60);
        {
            View view;
            InitWindow(view.windowW(), view.windowH(), "Raysweeper");

            while (!WindowShouldClose()) {
                BeginDrawing();
                view.draw();
                EndDrawing();
            }
        }

        CloseWindow();
        return 0;
    }
}

int main(void)
{
    return Mines::runMinesweeper();
}