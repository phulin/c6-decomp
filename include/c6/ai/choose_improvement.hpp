#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ChooseImprovementNode
namespace GameCore::AI::BehaviorTree {
class ChooseImprovementNode {
public:
    // XP2 declaration 0x26de530
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26de9a0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold
