#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI::BehaviorTree {

class SequenceNode {
public:
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data);
    static unsigned int Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision);
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int index, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision, const Manager& manager);
};

} // namespace GameCore::AI::BehaviorTree
