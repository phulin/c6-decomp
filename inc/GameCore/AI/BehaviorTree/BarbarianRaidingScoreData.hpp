#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct BarbarianRaidingScoreData {
    GameCore::AI::BehaviorTree::SharedData<const int> TribeNumber;
    GameCore::AI::BehaviorTree::SharedData<const int> NeededScore;
    GameCore::AI::BehaviorTree::SharedData<const bool> SignalAtStart;
    bool HasSignaled;
};

} // namespace GameCore::AI::BehaviorTree
