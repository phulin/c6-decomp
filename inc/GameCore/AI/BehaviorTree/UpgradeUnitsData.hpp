#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct UpgradeUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const bool> CanDelete;
};

} // namespace GameCore::AI::BehaviorTree
