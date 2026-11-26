#include "raylib.h"
#include "view.h"
#include "model.h"

namespace Mines {
    int runMinesweeper() {
        Model model;
        model.initBoard();

        SetTargetFPS(60);
        {
            View view;
            InitWindow(view.windowW(), view.windowH(), "Raysweeper");

            while (!WindowShouldClose()) {
                BeginDrawing();
                view.draw(model);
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