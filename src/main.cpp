#include "raylib.h"
#include "view.h"
#include "model.h"
#include "controller.h"

namespace Mines {
    int runMinesweeper() {
        Model model;
        model.initBoard();
        Controller controller;

        SetTargetFPS(60);
        {
            InitWindow(View::windowW(), View::windowH(), "Raysweeper");
            View view;
            while (!WindowShouldClose()) {
                controller.handleInput(model);
                model.updateTimer();
                BeginDrawing();
                view.draw(model);
                EndDrawing();
            }
        }

        CloseWindow();
        return 0;
    }
}

int main() {
    return Mines::runMinesweeper();
}