#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/CivicTypes.hpp"

namespace GameCore::AI::BehaviorTree {

using CivicPriority = GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>;

} // namespace GameCore::AI::BehaviorTree
