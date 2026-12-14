#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class NavalChooseTargetDecorator {
public:
    // XP2 declaration 0x26e9230
    static unsigned int Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26e9240
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26e9560
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26e9570
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};

} // namespace xp2::GameCore::AI::BehaviorTree
