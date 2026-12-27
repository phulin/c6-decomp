#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/DistrictTypes.hpp"

namespace GameCore::AI::BehaviorTree {

using DistrictPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>;

} // namespace GameCore::AI::BehaviorTree
