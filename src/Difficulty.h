#pragma once

namespace Mines {
	class Difficulty {
	public:
		int width;
		int height;
		int mines;

		Difficulty(int w, int h, int m) {
			width = w;
			height = h;
			mines = m;
		}
	};
}