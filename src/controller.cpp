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


		// Mouse Input
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			std::optional<Vector2> optCoor = Layout::cellAt(GetMousePosition());
			if (optCoor != std::nullopt) {
				Vector2 coor = optCoor.value();
				model.tryMove(coor.x, coor.y);
			}
		}
		else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
			std::optional<Vector2> optCoor = Layout::cellAt(GetMousePosition());
			if (optCoor != std::nullopt) {
				Vector2 coor = optCoor.value();
				model.tryFlag(coor.x, coor.y);
			}
		}
	}
}