#pragma once
#include <vector>
#include "cell.h"
#include <random>

namespace Mines {
	class Model {
	public:
		static constexpr int boardWidth = 9;
		static constexpr int boardHeight = 9;
		static constexpr int mines = 10;


		bool firstClick = true;
		bool debug = false;

		std::vector < std::vector<Cell>> board;

		enum class GameState { WON, LOST, PLAYING };
		GameState gameState = GameState::PLAYING;

		// Class Functions
		void initBoard();
		GameState state() const;
		void setMines(int x, int y);
		void tryMove(int x, int y);
		void tryFlag(int x, int y);

		void reset();
	private:
		void setAdjacentCounts();
		void gameOver();
		void winCheck();
		void win();
	};
}