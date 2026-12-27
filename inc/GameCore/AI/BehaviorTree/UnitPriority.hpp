#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::AI::BehaviorTree {

using UnitPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>;

} // namespace GameCore::AI::BehaviorTree
