#include "model.h"
#include <iostream>

namespace Mines {
	/*
	* initBoard
	* 
	* Initializes the game board and fills it with base cells. Sets board size and mines based on current difficulty level.
	* 
	* Parameters: None
	* 
	* Return: None
	*/
	void Model::initBoard() {
		switch (diffState) {
			case DifficultyState::EASY:
				boardWidth = 9;
				boardHeight = 9;
				mines = 10;
				break;
			case DifficultyState::MEDIUM:
				boardWidth = 16;
				boardHeight = 16;
				mines = 40;
				break;
			case DifficultyState::HARD:
				boardWidth = 30;
				boardHeight = 16;
				mines = 99;
				break;
		}
		Top = View::windowH() / 4 + View::windowH() / 20;
		CellSize = (3 * View::windowH() / 4) / boardHeight * 0.9;
		Left = (View::windowW() - CellSize * boardWidth) / 2;
		Model::board.assign(boardWidth, std::vector<Cell>(boardHeight, { false, Cell::CellState::UNREVEALED }));
	} 

	/*
	* setMines
	* 
	* Randomly sets mines number of cells to be mines. Will avoid cell at x, y
	* 
	* Parameters: int x, x coordinate of cell that cannot be a mine
	*			  int y, y coordinate of cell that cannot be a mine
	* 
	* Return: None
	*/
	void Model::setMines(int x, int y) {
		// Create randomization sequence
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<int> distribX(0, boardWidth - 1);
		std::uniform_int_distribution<int> distribY(0, boardHeight - 1);

		int placedMines = 0;

		// Loop until mines number of cells have been turned into mines
		while (placedMines < mines) {
			// Randomize x and y coordinate
			int randX = distribX(gen);
			int randY = distribY(gen);
			// Check if randomized coordinate is not the cell to avoid and is not already a mine
			if (x != randX && y != randY && !board[randX][randY].isMine) {
				board[randX][randY].isMine = true;
				placedMines++;
			}
		}
		// Set the adjacent mine counts through setAdjacentCounts()
		setAdjacentCounts();
	}

	/*
	* setAdjacentCounts
	* 
	* Counts the number of mines surrounding a cell
	* 
	* Parameters: None
	* 
	* Return: None
	*/
	void Model::setAdjacentCounts() {
		// Loop through each cell
		for (int i = 0; i < boardWidth; i++) {
			for (int j = 0; j < boardHeight; j++) {

				// Loop through neighbour cells
				for (int r : {-1, 0, 1}) {
					for (int c : {-1, 0, 1}) {

						// If we are at the cell we are counting adjacent mines for continue
						if (r == 0 && c == 0) {
							continue;
						}

						// Get the board coordinate to check
						int x = i + r;
						int y = j + c;

						// Check that coordinate is within board size
						if (x >= 0 && x < boardWidth && y >= 0 && y < boardHeight) {
							// If the cell is a mine increase adjacent mines count
							if (board[x][y].isMine) {
								board[i][j].adjacentMines++;
							}
						}

					}
				}
			}
		}
	}

	/*
	* tryMove
	* 
	* Reveals the cell at (x, y). If first cell revealed, switch gameState to PLAYING
	* and set mines avoiding placing a mine at first cell revealed.
	* 
	* Parameters: int x, x coordinate of cell to reveal
	*			  int y, y coordinate of cell to reveal
	* 
	* Return: None
	*/
	void Model::tryMove(int x, int y) {
		if (gameState == GameState::GAME_START) {
			gameState = GameState::PLAYING;
		}
		if (gameState == GameState::PLAYING) {
			// If first click, set first click to false and set mines avoiding the first cell
			if (firstClick) {
				firstClick = false;
				setMines(x, y);
			}
			// If cell is in UNREVEALED or QUESTION state, set cell to REVEALED state
			if (board[x][y].state == Cell::CellState::UNREVEALED || board[x][y].state == Cell::CellState::QUESTION) {
				board[x][y].state = Cell::CellState::REVEALED;
				// Check if revealed cell is a mine
				if (board[x][y].isMine) {
					// Record coordinates of revealed cell that lost the game
					gameLostX = x;
					gameLostY = y;
					// Call gameOver to end the game
					gameOver();
				}
				else if (board[x][y].adjacentMines == 0) {
					zeroCascade(x, y);
				}
			}
			// After revealing if gameState is still PLAYING, check for win
			if (gameState == GameState::PLAYING) {
				winCheck();
			}
			leftClicks++; // Increase number of left clicks
		}
	}

	/*
	* tryFlag
	* 
	* Handles placing flags on cell located at (x, y). Only works if in PLAYING state
	* If UNREVEALED state change to FLAGGED state.
	* If FLAGGED state change to QUESTION state.
	* If QUESTION state change to UNREVEALED state.
	* 
	* Parameters: int x, x coordinate of cell to operate on
	*			  int y, y coordinate of cell to operate on
	* 
	* Return: None
	*/
	void Model::tryFlag(int x, int y) {
		if (gameState == GameState::PLAYING) {
			if (board[x][y].state == Cell::CellState::UNREVEALED) {
				board[x][y].state = Cell::CellState::FLAGGED;
				flags++; // Increment placed flag count
			}
			else if (board[x][y].state == Cell::CellState::FLAGGED) {
				board[x][y].state = Cell::CellState::QUESTION;
				flags--; // Decrement placed flag count
			}
			else if (board[x][y].state == Cell::CellState::QUESTION) {
				board[x][y].state = Cell::CellState::UNREVEALED;
			}
			rightClicks++; // Increase number of righ clicks
		}
	}

	/*
	* state
	* 
	* Returns the current state of the game
	* 
	* Parameters: None
	* 
	* Return: GameState gameState, the state of the game
	*/
	Model::GameState Model::state() const {
		return gameState;
	}

	/*
	* reset
	* 
	* Resets the board and board date
	* 
	* Parameters: None
	* 
	* Return: None
	*/
	void Model::reset() {
		gameState = GameState::GAME_START;
		initBoard();
		firstClick = true;
		flags = 0;
		timer = 0.0f;
		leftClicks = 0;
		rightClicks = 0;
	}

	/*
	* updateTimer
	* 
	* Increases the timer by frame time if gameState is PLAYING
	* 
	* Parameters: None
	* 
	* Return: None
	*/
	void Model::updateTimer() {
		if (gameState == GameState::PLAYING) {
			timer += GetFrameTime();
		}
	}

	/*
	* gameOver
	* 
	* Changes game to lost state and reveals mines.
	* 
	* Parameters: None
	* 
	* Return: None
	*/
	void Model::gameOver() {
		gameState = GameState::LOST;
		// Loop through board setting all mine cells to revealed state
		for (int i = 0; i < boardWidth; i++) {
			for (int j = 0; j < boardHeight; j++) {
				if (board[i][j].isMine) {
					board[i][j].state = Cell::CellState::REVEALED;
				}
			}
		}
	}

	/*
	* winCheck
	* 
	* Checks if game is won by counting number of revealed cells.
	* If revealed cells is equal to number of non-mine cells the game is won.
	* 
	* Parameters: None
	* 
	* Return: None
	*/
	void Model::winCheck() {
		int revealed = 0;
		// Count number of revealed cells
		for (int i = 0; i < boardWidth; i++) {
			for (int j = 0; j < boardHeight; j++) {
				if (board[i][j].state == Cell::CellState::REVEALED) {
					revealed++;
				}
			}
		}
		// Number of non-mine cells is equal to area of board (total cell count) - mines
		// If revealed is equal to this number call the win function
		if (revealed == boardWidth * boardHeight - mines) {
			win();
		}
	}

	/*
	* win
	* 
	* Called on game reaching win condition.
	* 
	* Parameters: None
	* 
	* Return: None
	*/
	void Model::win() {
		gameState = GameState::WON;
		// Loop through board flagging all mine cells
		for (int i = 0; i < boardWidth; i++) {
			for (int j = 0; j < boardHeight; j++) {
				if (board[i][j].isMine) {
					board[i][j].state = Cell::CellState::FLAGGED;
				}
			}
		}
	}

	/*
	* printMineCounts
	* 
	* For debugging. Prints adjacent mines counts or M for a mine to the console.
	* 
	* Parameters: None
	* 
	* Return: None
	*/
	void Model::printMineCounts() {
		// Loop through board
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

	/*
	* pauseGame
	* 
	* Pauses the game by setting gameState to PAUSED state
	* 
	* Parameters: None
	* 
	* Return: None
	*/
	void Model::pauseGame() {
		if (gameState == GameState::PLAYING) {
			gameState = GameState::PAUSED;
		}
		else if (gameState == GameState::PAUSED) {
			gameState = GameState::PLAYING;
		}
	}

	void Model::changeToEasy() {
		diffState = DifficultyState::EASY;
		reset();
	}

	void Model::changeToMedium() {
		diffState = DifficultyState::MEDIUM;
		reset();
	}

	void Model::changeToHard() {
		diffState = DifficultyState::HARD;
		reset();
	}

	/*
	* zeroCascade
	* 
	* Loop through cells surrounding (x, y) and reveals them if not revealed.
	* If a cell that is revealed has zero adjacent mines then call zeroCascade on
	* that cell.
	* 
	* Parameters: int x, x coordinate of cell to zero cascade on
	*			  int y, y coordinate of cell to zero cascade on
	* 
	* Return: None
	*/
	void Model::zeroCascade(int x, int y) {
		// Loop through surrounding cells
		for (int r : {-1, 0, 1}) {
			for (int c : {-1, 0, 1}) {
				// Skip if center cell
				if (r == 0 && c == 0) {
					continue;
				}

				int i = r + x;
				int j = c + y;

				// Check if on board
				if (i >= 0 && i < boardWidth && j >= 0 && j < boardHeight) {
					// Check if not revealed yet
					if (board[i][j].state == Cell::CellState::UNREVEALED) {
						board[i][j].state = Cell::CellState::REVEALED;
						// Check if mine count is 0
						if (board[i][j].adjacentMines == 0) {
							zeroCascade(i, j); // Recursive call on this new cell
						}
					}
				}
			}
		}
		// After revealing if gameState is still PLAYING, check for win
		if (gameState == GameState::PLAYING) {
			winCheck();
		}
	}

	/*
	* chord
	* 
	* Reveal unflagged cells around (x, y) if number of
	* surrounding cells is equal to flag count.
	* 
	* Parameters: int x, x coordinate of cell to look at
	*			  int y, y coordinate of cell to look at
	* 
	* Return: None
	*/
	void Model::chord(int x, int y) {
		int flagCount = 0;

		// Loop through surrounding cells to count flags
		for (int r : {-1, 0, 1}) {
			for (int c : {-1, 0, 1}) {
				// Skip if center cell
				if (r == 0 && c == 0) {
					continue;
				}

				int i = r + x;
				int j = c + y;

				// Check if on board
				if (i >= 0 && i < boardWidth && j >= 0 && j < boardHeight) {
					// Check if not revealed yet
					if (board[i][j].state == Cell::CellState::FLAGGED) {
						flagCount++;
					}
				}
			}
		}
		int revealedCells = 0;
		// Check if flag count is equal to the number of adjacent mines
		if (flagCount == board[x][y].adjacentMines) {
			// Loop through and reveal cells
			for (int r : {-1, 0, 1}) {
				for (int c : {-1, 0, 1}) {
					// Skip if center cell
					if (r == 0 && c == 0) {
						continue;
					}

					int i = r + x;
					int j = c + y;

					// Check if on board
					if (i >= 0 && i < boardWidth && j >= 0 && j < boardHeight) {
						if (board[i][j].state == Cell::CellState::UNREVEALED) {
							board[i][j].state = Cell::CellState::REVEALED;
							revealedCells++;
							if (board[i][j].isMine) {
								// Record coordinates of revealed cell that lost the game
								gameLostX = i;
								gameLostY = j;
								// Call gameOver to end the game
								gameOver();
							}
							else if (board[i][j].adjacentMines == 0) {
								zeroCascade(i, j);
							}
						}
					}
				}
			}
		}
		if (revealedCells > 0) {
			usefulChords++;
		}
		else {
			wastedChords++;
		}
		// After revealing if gameState is still PLAYING, check for win
		if (gameState == GameState::PLAYING) {
			winCheck();
		}
	}

	/*
	* getBoard
	* 
	* Returns the rectangle that represents the entire board.
	* 
	* Parameters: None
	* 
	* Return: Rectangle, the dimensions and position of the game board
	*/
	Rectangle Model::getBoard() {
		return { Left, Top, boardWidth * CellSize, boardHeight * CellSize };
	}

	/*
	* cellRect
	* 
	* Returns the rectangle that represents the cell at position (x, y).
	* 
	* Parameters: int x, x coordinate of cell to get rectangle for
	*			  int y, y coordinate of cell to get rectangle for
	* 
	* Return: Rectangle, the rectangle that represents the cell at position (x, y)
	*/
	Rectangle Model::cellRect(int x, int y) {
		return { Left + x * CellSize, Top + y * CellSize, CellSize, CellSize };
	}

	/*
	* cellAt
	* 
	* Determines if a point is on the game board and if so which cell the point is on.
	* 
	* Parameters: Vector2 point, the coordinates to check if on board / what cell
	* 
	* Return: std::optional<Vector2>, the coordinate of the cell if on board otherwise null
	*/
	std::optional<Vector2> Model::cellAt(Vector2 point) {
		// First check if mouse is on the board (can exit out earlier if we check this before looping through board)
		if (CheckCollisionPointRec(point, getBoard())) {
			// On board so loop through board cells
			for (int i = 0; i < boardWidth; i++) {
				for (int j = 0; j < boardHeight; j++) {
					// Return if mouse is colliding with the current cells rect
					if (CheckCollisionPointRec(point, cellRect(i, j))) {
						Vector2 coor = { static_cast<float>(i), static_cast<float>(j) };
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