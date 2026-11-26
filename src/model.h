#pragma once
#include <vector>
#include "cell.h"

namespace Mines {
	class Model {
	public:
		static constexpr int boardWidth = 9;
		static constexpr int boardHeight = 9;
		std::vector < std::vector<Cell>> board;

		enum class GameState { WON, LOST, PLAYING };

		// Class Functions
		void initBoard();
		GameState state();
		void setMines();
	};
}