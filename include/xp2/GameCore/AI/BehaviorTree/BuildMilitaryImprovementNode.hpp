#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class BuildMilitaryImprovementNode {
public:
    // XP2 declaration 0x26d3980
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d3ea0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
    // XP2 declaration 0x26d3f20
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};

} // namespace xp2::GameCore::AI::BehaviorTree
