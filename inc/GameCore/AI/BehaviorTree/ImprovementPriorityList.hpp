#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

using ImprovementPriorityList = ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI::BehaviorTree
