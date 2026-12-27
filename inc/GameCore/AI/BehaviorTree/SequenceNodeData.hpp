#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct SequenceNodeData {
    GameCore::AI::BehaviorTree::SharedData<bool> Looping;
};

} // namespace GameCore::AI::BehaviorTree
