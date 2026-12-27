#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

struct ContractData {
    GameCore::AI::BehaviorTree::SharedData<int> Contract;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > MultiContracts;
    GameCore::AI::BehaviorTree::SharedData<const int> TurnsUntilRun;
    GameCore::AI::BehaviorTree::SharedData<const bool> BlockWhileRunning;
    GameCore::AI::BehaviorTree::SharedData<const int> TurnsRemaining;
    int TurnsRunning;
};

} // namespace GameCore::AI::BehaviorTree
