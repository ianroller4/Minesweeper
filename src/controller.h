#pragma once
#include "model.h"
#include "raylib.h"
#include "layout.h"

namespace Mines {
	class Controller {
	public:
		void handleInput(Model& model);
	};
}