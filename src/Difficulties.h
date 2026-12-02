#pragma once

#include "Difficulty.h"

namespace Mines {
	class Difficulties {
		Difficulty EASY = { 9, 9, 10 };
		Difficulty MEDIUM = { 16, 16, 40 };
		Difficulty HARD = { 30, 16, 99 };
	};
}