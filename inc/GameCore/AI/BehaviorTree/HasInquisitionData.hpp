#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct HasInquisitionData {
    GameCore::AI::BehaviorTree::SharedData<const int> Unused;
};

} // namespace GameCore::AI::BehaviorTree
