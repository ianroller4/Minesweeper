#include "controller.h"

namespace Mines {
	void Controller::handleInput(Model& model) {
		// Debug mode
		if (IsKeyDown(KEY_Q)) {
			model.debug = true;
		}
		else {
			model.debug = false;
		}

		// Print mine counts
		if (IsKeyPressed(KEY_T)) {
			model.printMineCounts();
		}

		// Check for reset
		if (IsKeyPressed(KEY_R)) {
			model.reset();
		}

		if (IsKeyPressed(KEY_P)) {
			model.pauseGame();
		}

		if (IsKeyPressed(KEY_ONE)) {
			model.changeToEasy();
		}

		if (IsKeyPressed(KEY_TWO)) {
			model.changeToMedium();
		}

		if (IsKeyPressed(KEY_THREE)) {
			model.changeToHard();
		}

		// Mouse Input
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			std::optional<Vector2> optCoor = model.cellAt(GetMousePosition());
			if (optCoor != std::nullopt) {
				Vector2 coor = optCoor.value();
				model.tryMove(coor.x, coor.y);
			}
		}
		else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
			std::optional<Vector2> optCoor = model.cellAt(GetMousePosition());
			if (optCoor != std::nullopt) {
				Vector2 coor = optCoor.value();
				model.tryFlag(coor.x, coor.y);
			}
		}
		else if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)) {
			std::optional<Vector2> optCoor = model.cellAt(GetMousePosition());
			if (optCoor != std::nullopt) {
				Vector2 coor = optCoor.value();
				model.chord(coor.x, coor.y);
			}
		}
	}
}