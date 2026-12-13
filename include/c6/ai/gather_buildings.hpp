#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::GatherBuildingsNode
namespace GameCore::AI::BehaviorTree {
class GatherBuildingsNode {
public:
    // XP2 declaration 0x26e4020
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26e4030
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold
