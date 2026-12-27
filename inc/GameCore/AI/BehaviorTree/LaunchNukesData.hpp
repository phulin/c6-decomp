#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct LaunchNukesData {
    GameCore::AI::BehaviorTree::SharedData<const bool> TargetUnits;
};

} // namespace GameCore::AI::BehaviorTree
