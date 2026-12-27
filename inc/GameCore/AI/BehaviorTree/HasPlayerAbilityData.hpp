#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct HasPlayerAbilityData {
    GameCore::AI::BehaviorTree::SharedData<const bool> FailIfNone;
    GameCore::AI::BehaviorTree::SharedData<const bool> BuildersMakeWonders;
    GameCore::AI::BehaviorTree::SharedData<const bool> BuildersMakeDistricts;
    bool HasPassed;
};

} // namespace GameCore::AI::BehaviorTree
