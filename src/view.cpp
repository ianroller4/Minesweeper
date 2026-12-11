#include "view.h"

namespace Mines {
	void View::draw(Model& model) {
		ClearBackground(LIGHTGRAY);

		// Draw Play Area
		// Draw Cells based on status
		drawBoard(model);

		// Debug Overlay
		if (model.debug) {
			drawDebugOverlay(model);
		}

		// Draw Grid Overlay
		drawGridOverlay(model);

		// Draw Selection Rect
		drawSelectionRect(model);

		drawGameStats(model);

		if (model.state() == Model::GameState::LOST) {
			drawLossHighlights(model);
		}

		//// Draw Click Counts
		//std::string leftClickStr = "Left Clicks: " + std::to_string(model.leftClicks);
		//std::string rightClickStr = "Right Clicks: " + std::to_string(model.rightClicks);
		//DrawText(leftClickStr.c_str(), windowW() - infoBoxWidth, 400, 20, WHITE);
		//DrawText(rightClickStr.c_str(), windowW() - infoBoxWidth, 450, 20, WHITE);

		if (model.state() == Model::GameState::PAUSED) {
			drawPauseScreen(model);
		}
	}

	void View::drawGameStats(Model& model) {
		// Define Menu Board Sizes
		Rectangle topBoard = { 0, 0, windowW(), windowH() / 4 };
		Rectangle leftSideBoard = { 0, windowH() / 4, windowW() / 8, 3 * windowH() / 4 };
		Rectangle rightSideBoard = { 7 * windowW() / 8, windowH() / 4, windowW() / 8, 3 * windowH() / 4 };

		// Draw Menu Boards
		DrawRectangleRec(topBoard, DARKGRAY);
		DrawRectangleRec(leftSideBoard, DARKGRAY);
		DrawRectangleRec(rightSideBoard, DARKGRAY);

		// Draw Game Status
		drawGameStatus(model, topBoard, 100);

		// Draw Mine Count
		int mineCount = model.mines - model.flags;
		std::string mineCountStr = "Mines: " + std::to_string(mineCount);
		DrawText(mineCountStr.c_str(), leftSideBoard.width / 30, leftSideBoard.y + leftSideBoard.height / 10, 50, WHITE);

		// Draw Timer
		int time = (int)model.timer;
		std::string timerStr = "Time: " + std::to_string(time);
		DrawText(timerStr.c_str(), leftSideBoard.width / 30, leftSideBoard.y + 3 * leftSideBoard.height / 10, 50, WHITE);

		// Draw Click Counts
		std::string leftClickStr = "Left Clicks: " + std::to_string(model.leftClicks);
		std::string rightClickStr = "Right Clicks: " + std::to_string(model.rightClicks);
		DrawText(leftClickStr.c_str(), rightSideBoard.x + rightSideBoard.width / 30, rightSideBoard.y + rightSideBoard.height / 10, 25, WHITE);
		DrawText(rightClickStr.c_str(), rightSideBoard.x + rightSideBoard.width / 30, rightSideBoard.y + 3 * rightSideBoard.height / 10, 25, WHITE);

		// Draw Chord Stats
		std::string usefulChordsStr = "Useful Chords: " + std::to_string(model.usefulChords);
		std::string wastedChordsStr = "Useful Chords: " + std::to_string(model.wastedChords);
		DrawText(usefulChordsStr.c_str(), rightSideBoard.x + rightSideBoard.width / 30, rightSideBoard.y + 5 *rightSideBoard.height / 10, 25, WHITE);
		DrawText(wastedChordsStr.c_str(), rightSideBoard.x + rightSideBoard.width / 30, rightSideBoard.y + 7 * rightSideBoard.height / 10, 25, WHITE);
	}

	/* 
	* drawBoard
	* 
	* Draws the game board cells based on cell state.
	* 
	* Parameters: Model& model, the model instance to check
	* 
	* Return: None
	*/
	void View::drawBoard(Model& model) {
		for (int i = 0; i < model.board.size(); i++) {
			for (int j = 0; j < model.board[i].size(); j++) {
				Rectangle r = model.cellRect(i, j);
				switch (model.board[i][j].state) {
				case Cell::CellState::UNREVEALED:
					DrawRectangleRec(r, BLUE);
					break;
				case Cell::CellState::REVEALED:
					DrawRectangleRec(r, GRAY);
					if (!model.board[i][j].isMine) {
						int mineNum = model.board[i][j].adjacentMines;
						Color numCol = WHITE;
						if (mineNum > 0) {
							switch (mineNum) {
							case 1:
								numCol = SKYBLUE;
								break;
							case 2:
								numCol = GREEN;
								break;
							case 3:
								numCol = RED;
								break;
							case 4:
								numCol = DARKBLUE;
								break;
							case 5:
								numCol = BROWN;
								break;
							case 6:
								numCol = BLUE;
								break;
							case 7:
								numCol = BLACK;
								break;
							case 8:
								numCol = GRAY;
								break;
							}
							DrawText(std::to_string(mineNum).c_str(), r.x + r.width / 2, r.y, 50, numCol);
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
				case Cell::CellState::QUESTION:
					DrawRectangleRec(r, BLUE);
					DrawCircle(r.x + r.width / 2, r.y + r.height / 2, r.width / 3, BLACK);
					break;
				}

			}
		}
	}

	void View::drawDebugOverlay(Model& model) {
		for (int i = 0; i < model.board.size(); i++) {
			for (int j = 0; j < model.board[i].size(); j++) {
				Rectangle r = model.cellRect(i, j);
				if (model.board[i][j].isMine) {
					DrawCircle(r.x + r.width / 2, r.y + r.height / 2, r.width / 3, RED);
				}
				else {
					int mineNum = model.board[i][j].adjacentMines;
					Color numCol = WHITE;
					if (mineNum > 0) {
						switch (mineNum) {
						case 1:
							numCol = SKYBLUE;
							break;
						case 2:
							numCol = GREEN;
							break;
						case 3:
							numCol = RED;
							break;
						case 4:
							numCol = DARKBLUE;
							break;
						case 5:
							numCol = BROWN;
							break;
						case 6:
							numCol = BLUE;
							break;
						case 7:
							numCol = BLACK;
							break;
						case 8:
							numCol = GRAY;
							break;
						}
						DrawText(std::to_string(mineNum).c_str(), r.x + r.width / 2, r.y, 50, numCol);
					}
				}
			}
		}
	}

	void View::drawGridOverlay(Model& model) {
		for (int i = 0; i < model.board.size(); i++) {
			for (int j = 0; j < model.board[i].size(); j++) {
				Rectangle r = model.cellRect(i, j);
				DrawRectangleLinesEx(r, 1, BLACK);
			}
		}
	}

	void View::drawSelectionRect(Model& model) {
		Vector2 mp = GetMousePosition();
		std::optional<Vector2> optCoor = model.cellAt(mp);
		if (optCoor != std::nullopt) {
			Vector2 coor = optCoor.value();
			DrawRectangleLinesEx(model.cellRect(coor.x, coor.y), 4, YELLOW);
		}
	}

	void View::drawLossHighlights(Model& model) {
		for (int i = 0; i < model.board.size(); i++) {
			for (int j = 0; j < model.board[i].size(); j++) {
				if (!model.board[i][j].isMine && model.board[i][j].state == Cell::CellState::FLAGGED) {
					Rectangle r = model.cellRect(i, j);
					DrawRectangleLinesEx(r, 4, GREEN);
				}
			}
		}
		Rectangle r = model.cellRect(model.gameLostX, model.gameLostY);
		DrawRectangleLinesEx(r, 4, GREEN);
	}

	void View::drawPauseScreen(Model& model) {
		Rectangle board = model.getBoard();
		DrawRectangleRec(board, DARKGRAY);
	}

	/*
	* drawGameStatus
	* 
	* Draws the text to inform the player the current state of the game.
	* 
	* Parameters: Model& model, the model instance to check
	*			  int left, horizontal buffer from left of window
	*			  int top, vertical buffer from top of window
	* 
	* Return: None
	*/
	void View::drawGameStatus(Model& model, Rectangle menuBoard, int fontSize) {
		int top = (menuBoard.height - fontSize) / 2;
		if (model.state() == Model::GameState::WON) {
			const char* text = "YOU WON";
			int textWidth = MeasureText(text, fontSize);
			int left = (menuBoard.width - textWidth) / 2;
			DrawText(text, left, top, fontSize, WHITE);
		}
		else if (model.state() == Model::GameState::LOST) {
			const char* text = "YOU LOST";
			int textWidth = MeasureText(text, fontSize);
			int left = (menuBoard.width - textWidth) / 2;
			DrawText(text, left, top, fontSize, WHITE);
		}
		else if (model.state() == Model::GameState::PAUSED) {
			const char* text = "GAME PAUSED";
			int textWidth = MeasureText(text, fontSize);
			int left = (menuBoard.width - textWidth) / 2;
			DrawText(text, left, top, fontSize, WHITE);
		}
		else if (model.state() == Model::GameState::GAME_START) {
			const char* text = "CLICK CELL TO START";
			int textWidth = MeasureText(text, fontSize);
			int left = (menuBoard.width - textWidth) / 2;
			DrawText(text, left, top, fontSize, WHITE);
		}
		else {
			const char* text = "PLAYING";
			int textWidth = MeasureText(text, fontSize);
			int left = (menuBoard.width - textWidth) / 2;
			DrawText(text, left, top, fontSize, WHITE);
		}
		
	}

	int View::windowW() {
		return 1920;
	}

	int View::windowH() {
		return 1080;
	}
}
