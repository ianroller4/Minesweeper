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
		if (gameState == GameState::PAUSED) {
			gameState = GameState::PLAYING;
		}
		if (gameState == GameState::PLAYING) {
			if (firstClick) {
				firstClick = false;
				setMines(x, y);
			}
			if (board[x][y].state == Cell::CellState::UNREVEALED || board[x][y].state == Cell::CellState::QUESTION) {
				board[x][y].state = Cell::CellState::REVEALED;
				if (board[x][y].isMine) {
					gameLostX = x;
					gameLostY = y;
					gameOver();
				}
			}
			if (gameState == GameState::PLAYING) {
				winCheck();
			}
			leftClicks++;
		}
	}

	void Model::tryFlag(int x, int y) {
		if (gameState == GameState::PLAYING) {
			if (board[x][y].state == Cell::CellState::UNREVEALED) {
				board[x][y].state = Cell::CellState::FLAGGED;
				flags++;
			}
			else if (board[x][y].state == Cell::CellState::FLAGGED) {
				board[x][y].state = Cell::CellState::QUESTION;
				flags--;
			}
			else if (board[x][y].state == Cell::CellState::QUESTION) {
				board[x][y].state = Cell::CellState::UNREVEALED;
			}
			rightClicks++;
		}
	}

	Model::GameState Model::state() const {
		return gameState;
	}

	void Model::reset() {
		gameState = GameState::PAUSED;
		initBoard();
		firstClick = true;
		flags = 0;
		timer = 0.0f;
		leftClicks = 0;
		rightClicks = 0;
	}

	void Model::updateTimer() {
		if (gameState == GameState::PLAYING) {
			timer += GetFrameTime();
		}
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
		int revealed = 0;
		for (int i = 0; i < boardWidth; i++) {
			for (int j = 0; j < boardHeight; j++) {
				if (board[i][j].state == Cell::CellState::REVEALED) {
					revealed++;
				}
			}
		}

		if (revealed == boardWidth * boardHeight - mines) {
			win();
		}
	}

	void Model::win() {
		gameState = GameState::WON;
		for (int i = 0; i < boardWidth; i++) {
			for (int j = 0; j < boardHeight; j++) {
				if (board[i][j].isMine) {
					board[i][j].state = Cell::CellState::FLAGGED;
				}
			}
		}
	}

	void Model::printMineCounts() {
		for (int i = 0; i < boardWidth; i++) {
			for (int j = 0; j < boardHeight; j++) {
				if (board[i][j].isMine) {
					std::cout << "M ";
				}
				else {
					std::cout << board[i][j].adjacentMines << " ";
				}
			}
			std::cout << '\n';
		}
	}

	void Model::pauseGame() {
		if (gameState == GameState::PLAYING) {
			gameState = GameState::PAUSED;
		}
		else if (gameState == GameState::PAUSED) {
			gameState = GameState::PLAYING;
		}
	}

	Rectangle Model::getBoard() {
		return { Left, Top, boardWidth * CellSize, boardHeight * CellSize };
	}

	Rectangle Model::cellRect(int x, int y) {
		return { Left + x * CellSize, Top + y * CellSize, CellSize, CellSize };
	}

	std::optional<Vector2> Model::cellAt(Vector2 point) {
		// First check if mouse is on the board (can exit out earlier if we check this before looping through board)
		if (CheckCollisionPointRec(point, getBoard())) {
			// On board so loop through board cells
			for (int i = 0; i < boardWidth; i++) {
				for (int j = 0; j < boardHeight; j++) {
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