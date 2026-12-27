#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct SpyChooseMissionData {
    GameCore::AI::BehaviorTree::SharedData<int> SpyOperation;
    GameCore::AI::BehaviorTree::SharedData<const int> MinimumOdds;
};

} // namespace GameCore::AI::BehaviorTree
