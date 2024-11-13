#pragma once

#include <vector>

enum class TypeOfPick {
	Ban,
	Pick,
};

namespace script_pattern {

	extern std::vector<std::pair<bool, TypeOfPick>> first_pick_pattern;
	extern std::vector<std::pair<bool, TypeOfPick>> second_pick_pattern;
}
