#pragma once

#include "Libraries.hpp"

#include "int32.hpp"

namespace GameCore::AI::BehaviorTree {

enum class BEHAVIOR_TREE_PRIORITY : int32 { BTP_NO_PRIORITY = 0, BTP_LOW_PRIORITY = 1, BTP_MEDIUM_PRIORITY = 2, BTP_HIGH_PRIORITY = 3, };

} // namespace GameCore::AI::BehaviorTree
