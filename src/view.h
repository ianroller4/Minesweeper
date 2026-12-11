#pragma once

#include "raylib.h"
#include "model.h"
#include "cell.h"
#include <string>

namespace Mines {
	class View {
	public:
		void draw(Model& model);

		static int windowW();

		static int windowH();
	private:
		void drawGameStatus(Model& model, Rectangle menuBoard, int fontSize);
		void drawBoard(Model& model);
		void drawDebugOverlay(Model& model);
		void drawGridOverlay(Model& model);
		void drawSelectionRect(Model& model);
		void drawLossHighlights(Model& model);
		void drawGameStats(Model& model);
		void drawPauseScreen(Model& model);
	};
}