#pragma once

#include <vector>

#include "../../enum/type_of_pick.h"

namespace script_pattern {

	extern std::vector<std::pair<bool, TypeOfPick>> first_pick_pattern;
	extern std::vector<std::pair<bool, TypeOfPick>> second_pick_pattern;
}
