#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct IsNearFalloutData {
    GameCore::AI::BehaviorTree::SharedData<int> Range;
};

} // namespace GameCore::AI::BehaviorTree
