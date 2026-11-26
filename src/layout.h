#pragma once

#include <optional>
#include "raylib.h"

namespace Mines {
	struct Layout {
        static constexpr float CellSize = 50.0f;
        static constexpr float Left = 20.0f;
        static constexpr float Top = 20.0f;

        static Rectangle board();

        static Rectangle cellRect(int x, int y);

        static std::optional<Vector2> cellAt(Vector2 point);
	};
}