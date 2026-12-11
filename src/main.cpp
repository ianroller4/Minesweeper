#include "raylib.h"
#include "view.h"
#include "model.h"
#include "controller.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

namespace Mines {
    static void runMinesweeper() {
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
    }
}

int main() {
    #if defined(PLATFORM_WEB)
        emscripten_set_main_loop(Mines::runMinesweeper, 0, 1);
    #else
        Mines::runMinesweeper();
    #endif
}