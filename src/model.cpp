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
			if (x != randX && y != randY) {
				board[randX][randY].isMine = true;
				placedMines++;
			}
		}
		// Loop through each cell
		for (int i = 0; i < board.size(); i++) {
			for (int j = 0; j < board[i].size(); j++) {
				// Loop through neighbour cells
				for (int r = i - 1; r < i + 1; r++) {
					for (int c = j - 1; c < j + 1; c++) {
						// Check if in bounds
						if (r >= 0 && c >= 0 && r < board.size() && c < board[i].size()) {
							// Check if is mine
							if (board[r][c].isMine) {
								std::cout << "Sadie\n";
								board[i][j].adjacentMines++;
								std::cout << board[i][j].adjacentMines << '\n';
							}
						}
					}
				}
			}
		}
	}

	void Model::tryMove(int x, int y) {
		if (firstClick) {
			firstClick = false;
			setMines(x, y);
		}
		if (board[x][y].state == Cell::CellState::UNREVEALED) {
			board[x][y].state = Cell::CellState::REVEALED;
		}
	}

	//Model::GameState Model::state() {

	//}
}