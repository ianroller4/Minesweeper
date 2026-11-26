#pragma once

namespace Mines {
	class Cell {
	public:
		bool isMine;
		int adjacentMines;

		enum class CellState { UNREVEALED, REVEALED, FLAGGED };

		CellState state;

		Cell(bool mine, CellState s) {
			isMine = mine;
			state = s;
			adjacentMines = 0;
		}
	};
}