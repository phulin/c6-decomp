#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/IDType.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct SettleActionData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > SettlerUnit;
    GameCore::IDType ChosenSettler;
};

} // namespace GameCore::AI::BehaviorTree
