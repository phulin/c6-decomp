#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct BarbarianSpawnRateData {
    GameCore::AI::BehaviorTree::SharedData<const int> TribeNumber;
    GameCore::AI::BehaviorTree::SharedData<const int> NewRate;
    GameCore::AI::BehaviorTree::SharedData<const bool> RaidingForce;
};

} // namespace GameCore::AI::BehaviorTree
