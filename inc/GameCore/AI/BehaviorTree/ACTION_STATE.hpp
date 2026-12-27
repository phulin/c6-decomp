#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::BehaviorTree {

enum class ACTION_STATE : int { BT_READY = 0, BT_SUCCESS = 1, BT_RUNNING = 2, BT_FAILURE = 3, BT_ERROR = 4, BT_DEFERRED = 5, BT_NUM = 6, };

} // namespace GameCore::AI::BehaviorTree
