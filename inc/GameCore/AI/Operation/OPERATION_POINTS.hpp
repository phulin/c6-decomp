#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Operation {

enum OPERATION_POINTS { OP_NO_POSITION = -1, OP_RALLY_POSITION = 0, OP_TARGET_POSITION = 1, OP_RETREAT_POSITION = 2, OP_CURRENT_TEAM_POSITION = 3, OP_BATTLE_POSITION = 4, OP_NONWAR_TARGET_POSITION = 5, NUM_OP_POSITIONS = 6, };

} // namespace GameCore::AI::Operation
