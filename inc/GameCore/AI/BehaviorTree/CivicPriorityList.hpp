#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/CivicTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

using CivicPriorityList = ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI::BehaviorTree
