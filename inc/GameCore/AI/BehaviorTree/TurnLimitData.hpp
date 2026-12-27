#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct TurnLimitData {
    GameCore::AI::BehaviorTree::SharedData<const int> TurnLimit;
    GameCore::AI::BehaviorTree::SharedData<const bool> FailAtLimit;
    GameCore::AI::BehaviorTree::SharedData<const bool> TurnLimitIsMinimum;
    int NumTurns;
};

} // namespace GameCore::AI::BehaviorTree
