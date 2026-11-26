#include "view.h"

namespace Mines {
	void View::draw() {
		ClearBackground(LIGHTGRAY);
	}

	int View::windowW() {
		return 600;
	}

	int View::windowH() {
		return 600;
	}
}