#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct OperationPillageData {
    GameCore::AI::BehaviorTree::SharedData<const bool> PillageDistricts;
    GameCore::AI::BehaviorTree::SharedData<const bool> PillageImprovements;
    GameCore::AI::BehaviorTree::SharedData<const bool> GoodyHuts;
};

} // namespace GameCore::AI::BehaviorTree
