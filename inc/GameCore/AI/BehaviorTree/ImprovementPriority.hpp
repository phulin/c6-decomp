#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/ImprovementTypes.hpp"

namespace GameCore::AI::BehaviorTree {

using ImprovementPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>;

} // namespace GameCore::AI::BehaviorTree
