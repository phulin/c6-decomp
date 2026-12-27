#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct IsAtWarData {
    GameCore::AI::BehaviorTree::SharedData<int> MinimumNeeded;
    GameCore::AI::BehaviorTree::SharedData<bool> IncludeBarbarians;
    GameCore::AI::BehaviorTree::SharedData<const bool> WithOperationTarget;
    GameCore::AI::BehaviorTree::SharedData<const bool> SkipMinors;
    int CurrentWars;
};

} // namespace GameCore::AI::BehaviorTree
