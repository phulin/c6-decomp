#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI::BehaviorTree {

class ContractManagerDecorator {
public:
    static unsigned int Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision);
private:
    static bool UpdateContract(GameCore::AI::Control::Handle & contract, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, bool pastLimit, bool blockChild, bool isCountdown, GameCore::AI::BehaviorTree::ACTION_STATE & currentState);
public:
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26daff0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};

} // namespace GameCore::AI::BehaviorTree
