#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct OperationNavalEscortData {
    GameCore::AI::BehaviorTree::SharedData<const int> MovePosition;
    int EscortsNeeded;
    int EscortsRecruited;
};

} // namespace GameCore::AI::BehaviorTree
