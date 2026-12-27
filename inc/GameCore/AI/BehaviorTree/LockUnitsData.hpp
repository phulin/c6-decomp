#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct LockUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const bool> Lock;
    GameCore::AI::BehaviorTree::SharedData<const bool> SendReadySignal;
};

} // namespace GameCore::AI::BehaviorTree
