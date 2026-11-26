#pragma once

#include "raylib.h"

namespace Mines {
	class View {
	public:
		void draw();

		static int windowW();

		static int windowH();
	};
}