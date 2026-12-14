#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class CanAlphaStrikeCityNode {
public:
    // XP2 declaration 0x26f4bc0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26f4ea0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};

} // namespace xp2::GameCore::AI::BehaviorTree
