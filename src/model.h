#pragma once
#include <vector>
#include "cell.h"
#include "raylib.h"
#include <random>
#include <iostream>
#include <array>
#include <optional>
#include "Difficulties.h"
#include "view.h"

namespace Mines {
	class Model {
	public:
		// Current Board Values
		int boardWidth = 9; // Width of game board
		int boardHeight = 9; // Height of game board
		int mines = 10; // Number of mines placed

		// Game Board
		std::vector < std::vector<Cell>> board;

		// Difficulty Values
		enum class DifficultyState { EASY, MEDIUM, HARD };
		DifficultyState diffState = DifficultyState::EASY;

		// Game stats data
		int flags = 0; // Count of placed flags
		float timer = 0; // Game timer
		int leftClicks = 0; // Count of left clicks
		int rightClicks = 0; // Count of right clicks
		int gameLostX; // X coordinate of mine that lost the game
		int gameLostY; // Y coordinate of mine that lost the game
		bool firstClick = true; // Whether or not the player has done their first move
		int usefulChords = 0;
		int wastedChords = 0;

		// Debug Mode
		bool debug = false; 

		// Game State
		enum class GameState { WON, LOST, PLAYING, PAUSED, GAME_START };
		GameState gameState = GameState::GAME_START;

		// Model Class Functions
		void initBoard();
		GameState state() const;
		void setMines(int x, int y);
		void tryMove(int x, int y);
		void tryFlag(int x, int y);
		void reset();
		void updateTimer();
		void printMineCounts();
		void pauseGame();
		void chord(int x, int y);

		// Difficulty Functions
		void changeToEasy();
		void changeToMedium();
		void changeToHard();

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
		void zeroCascade(int x, int y);
	};
}