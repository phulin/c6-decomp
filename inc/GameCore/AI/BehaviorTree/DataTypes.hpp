#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree {

enum class DataTypes : int { UNIT_LIST = 0, TECH_LIST = 1, BUILDING_LIST = 2, INT_DATA = 3, BOOL_DATA = 4, MAP_POINT_DATA = 5, STRING_DATA = 6, IMPROVEMENT_LIST = 7, ID_LIST = 8, FIXED_POINT_DATA = 9, DISTRICT_LIST = 10, CIVICS_LIST = 11, NUM_TREE_DATA_TYPES = 12, };

} // namespace GameCore::AI::BehaviorTree
