#pragma once
#include <vector>
#include "cell.h"
#include "raylib.h"
#include <random>
#include <iostream>
#include <array>
#include <optional>

namespace Mines {
	class Model {
	public:
		static constexpr int boardWidth = 9;
		static constexpr int boardHeight = 9;
		static constexpr int mines = 10;

		int flags = 0;
		float timer = 0;

		bool firstClick = true;
		bool debug = false;

		int leftClicks = 0;
		int rightClicks = 0;

		int gameLostX;
		int gameLostY;

		std::vector < std::vector<Cell>> board;

		enum class GameState { WON, LOST, PLAYING, PAUSED };
		GameState gameState = GameState::PAUSED;

		// Class Functions
		void initBoard();
		GameState state() const;
		void setMines(int x, int y);
		void tryMove(int x, int y);
		void tryFlag(int x, int y);
		void reset();
		void updateTimer();
		void printMineCounts();
		void changeDifficulty(int dif);
		void pauseGame();

		// Board Layout Information and Functions
		float CellSize = 50.0f;
		float Left = 20.0f;
		float Top = 20.0f;

		Rectangle getBoard();
		Rectangle cellRect(int x, int y);
		std::optional<Vector2> cellAt(Vector2 point);

	private:
		void setAdjacentCounts();
		void gameOver();
		void winCheck();
		void win();
	};
}