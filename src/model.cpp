#include "model.h"

namespace Mines {
	void Model::initBoard() {
		Model::board.assign(boardWidth, std::vector<Cell>(boardHeight, { false, Cell::CellState::UNREVEALED }));
	} 

	void Model::setMines() {

	}

	//Model::GameState Model::state() {

	//}
}