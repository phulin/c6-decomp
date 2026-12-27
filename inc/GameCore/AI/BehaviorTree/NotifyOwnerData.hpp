#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct NotifyOwnerData {
    GameCore::AI::BehaviorTree::SharedData<const int> ExtraData;
};

} // namespace GameCore::AI::BehaviorTree
