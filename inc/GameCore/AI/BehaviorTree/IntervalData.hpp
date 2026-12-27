#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct IntervalData {
    GameCore::AI::BehaviorTree::SharedData<const int> IntervalDuration;
    int LastGoodUpdate;
};

} // namespace GameCore::AI::BehaviorTree
