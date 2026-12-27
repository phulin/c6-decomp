#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct OperationAttackUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const bool> NearbyUnits;
    GameCore::AI::BehaviorTree::SharedData<const bool> LineOfMarch;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowUnequalAttacks;
    GameCore::AI::BehaviorTree::SharedData<const bool> AlwaysRunning;
    GameCore::AI::BehaviorTree::SharedData<const bool> NearTarget;
    bool EnemiesNear;
};

} // namespace GameCore::AI::BehaviorTree
