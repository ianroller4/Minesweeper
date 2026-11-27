#include "view.h"

namespace Mines {
	void View::draw(const Model& model) {
		ClearBackground(LIGHTGRAY);
		// Draw Play Area
		// Draw Cells based on status
		for (int i = 0; i < model.board.size(); i++) {
			for (int j = 0; j < model.board[i].size(); j++) {
				Rectangle r = Layout::cellRect(i, j);
				switch (model.board[i][j].state) {
					case Cell::CellState::UNREVEALED:
						DrawRectangleRec(r, BLUE);
						break;
					case Cell::CellState::REVEALED:
						DrawRectangleRec(r, GRAY);
						if (!model.board[i][j].isMine) {
							int mineNum = model.board[i][j].adjacentMines;
							if (mineNum > 0) {
								DrawText(std::to_string(mineNum).c_str(), r.x + r.width/2, r.y, 50, DARKGREEN);
							}
						}
						else {
							DrawCircle(r.x + r.width / 2, r.y + r.height / 2, r.width / 3, RED);
						}
						break;
					case Cell::CellState::FLAGGED:
						DrawRectangleRec(r, BLUE);
						DrawCircle(r.x + r.width / 2, r.y + r.height / 2, r.width / 3, ORANGE);
						break;
				}

			}
		}
		// Draw Grid Overlay
		for (int i = 0; i < model.board.size(); i++) {
			for (int j = 0; j < model.board[i].size(); j++) {
				Rectangle r = Layout::cellRect(i, j);
				DrawRectangleLinesEx(r, 1, BLACK);
			}
		}
		// Draw Selection Rect
		Vector2 mp = GetMousePosition();
		std::optional<Vector2> optCoor = Layout::cellAt(mp);
		if (optCoor != std::nullopt) {
			Vector2 coor = optCoor.value();
			DrawRectangleLinesEx(Layout::cellRect(coor.x, coor.y), 4, YELLOW);
		}

		// Draw Info Box
		int infoBoxWidth = windowW() / 3;
		DrawRectangle(windowW() - infoBoxWidth, 0, infoBoxWidth, windowH(), DARKGRAY);
	}

	int View::windowW() {
		return 900;
	}

	int View::windowH() {
		return 600;
	}
}