#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/TechTypes.hpp"

namespace GameCore::AI::BehaviorTree {

using TechPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>;

} // namespace GameCore::AI::BehaviorTree
