#include "model.h"
#include <iostream>

namespace Mines {
	void Model::initBoard() {
		Model::board.assign(boardWidth, std::vector<Cell>(boardHeight, { false, Cell::CellState::UNREVEALED }));
	} 

	void Model::setMines(int x, int y) {
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<int> distribX(0, boardWidth - 1);
		std::uniform_int_distribution<int> distribY(0, boardHeight - 1);

		int placedMines = 0;
		while (placedMines < mines) {
			int randX = distribX(gen);
			int randY = distribY(gen);
			if (x != randX && y != randY && !board[randX][randY].isMine) {
				board[randX][randY].isMine = true;
				placedMines++;
			}
		}
		setAdjacentCounts();
	}

	void Model::setAdjacentCounts() {
		// Loop through each cell
		for (int i = 0; i < boardWidth; i++) {
			for (int j = 0; j < boardHeight; j++) {

				// Loop through neighbour cells
				for (int r : {-1, 0, 1}) {
					for (int c : {-1, 0, 1}) {

						if (r == 0 && c == 0) {
							continue;
						}

						int x = i + r;
						int y = j + c;

						if (x >= 0 && x < boardWidth && y >= 0 && y < boardHeight) {
							if (board[x][y].isMine) {
								board[i][j].adjacentMines++;
							}
						}

					}
				}
			}
		}
	}

	void Model::tryMove(int x, int y) {
		if (gameState == GameState::PLAYING) {
			if (firstClick) {
				firstClick = false;
				setMines(x, y);
			}
			if (board[x][y].state == Cell::CellState::UNREVEALED) {
				board[x][y].state = Cell::CellState::REVEALED;
				if (board[x][y].isMine) {
					gameOver();
				}
			}
		}
	}

	void Model::tryFlag(int x, int y) {
		if (gameState == GameState::PLAYING) {
			if (board[x][y].state == Cell::CellState::UNREVEALED) {
				board[x][y].state = Cell::CellState::FLAGGED;
			}
			else if (board[x][y].state == Cell::CellState::FLAGGED) {
				board[x][y].state = Cell::CellState::UNREVEALED;
			}
		}
	}

	Model::GameState Model::state() const {
		return gameState;
	}

	void Model::reset() {
		gameState = GameState::PLAYING;
		initBoard();
		firstClick = true;
	}

	void Model::gameOver() {
		gameState = GameState::LOST;
		for (int i = 0; i < boardWidth; i++) {
			for (int j = 0; j < boardHeight; j++) {
				if (board[i][j].isMine) {
					board[i][j].state = Cell::CellState::REVEALED;
				}
			}
		}
	}

	void Model::winCheck() {

	}

	void Model::win() {

	}
}