#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct GetterData {
    static const int MAX_TREE_DATA = 9;
    GameCore::AI::BehaviorTree::SharedData<void *> Get[9];
};

} // namespace GameCore::AI::BehaviorTree
