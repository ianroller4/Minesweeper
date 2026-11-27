#include "controller.h"

namespace Mines {
	void Controller::handleInput(Model& model) {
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