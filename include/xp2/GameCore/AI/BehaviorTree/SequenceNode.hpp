#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class SequenceNode {
public:
    // XP2 declaration 0x26dcc60
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data);
    // XP2 declaration 0x26dcc70
    static unsigned int Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26dcc80
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int index, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
};

} // namespace xp2::GameCore::AI::BehaviorTree
