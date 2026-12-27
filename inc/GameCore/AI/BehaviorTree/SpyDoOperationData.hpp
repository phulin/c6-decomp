#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct SpyDoOperationData {
    GameCore::AI::BehaviorTree::SharedData<const int> SpyOperation;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowGainSources;
    GameCore::AI::BehaviorTree::SharedData<const int> MinimumOdds;
    bool HasStartedOp;
    bool GainingSources;
};

} // namespace GameCore::AI::BehaviorTree
