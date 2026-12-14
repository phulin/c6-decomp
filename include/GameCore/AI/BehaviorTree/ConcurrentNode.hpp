#pragma once

#include "xp2/types.hpp"

namespace GameCore::AI::BehaviorTree {

class ConcurrentNode {
public:
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data);
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision, const Manager& manager);
};

} // namespace GameCore::AI::BehaviorTree
