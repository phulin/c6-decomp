#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/BuildingTypes.hpp"

namespace GameCore::AI::BehaviorTree {

using BuildingPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>;

} // namespace GameCore::AI::BehaviorTree
