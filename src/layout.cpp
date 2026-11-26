#include "layout.h"
#include "model.h"

namespace Mines {
    Rectangle Layout::board() {
        return { Left, Top, Model::boardWidth * CellSize, Model::boardHeight * CellSize }; // Replace with the rectangle covering all cells.
    }

    Rectangle Layout::cellRect(int x, int y) {
        // TODO by You.
        return { Left + x * CellSize, Top + y * CellSize, CellSize, CellSize };
    }

    std::optional<Vector2> Layout::cellAt(Vector2 point) {
        // First check if mouse is on the board (can exit out earlier if we check this before looping through board)
        if (CheckCollisionPointRec(point, board())) {
            // On board so loop through board cells
            for (int i = 0; i < Model::boardWidth; i++) {
                for (int j = 0; j < Model::boardHeight; j++) {
                    // Return if mouse is colliding with the current cells rect
                    if (CheckCollisionPointRec(point, cellRect(i, j))) {
                        Vector2 coor = { i, j };
                        return coor;
                    }
                }
            }
        }
        else {
            // Return nullopt only when the point is off the board. You can use board() to detect this.
            return std::nullopt;
        }
    }
}