#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct OperationProtectUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const int> ProtectPercent;
    GameCore::AI::BehaviorTree::SharedData<const int> ProtectOutsideRange;
    bool EndangeredUnits;
};

} // namespace GameCore::AI::BehaviorTree
