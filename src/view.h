#pragma once

#include "raylib.h"
#include "model.h"
#include "cell.h"
#include "layout.h"
#include <string>

namespace Mines {
	class View {
	public:
		void draw(const Model& model);

		static int windowW();

		static int windowH();
	};
}