#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct ConcurrentNodeData {
    GameCore::AI::BehaviorTree::SharedData<int> MaxFailures;
    GameCore::AI::BehaviorTree::SharedData<const bool> ExitOnSuccess;
    int CurrentFailures;
    uint LastChildIndex;
};

} // namespace GameCore::AI::BehaviorTree
