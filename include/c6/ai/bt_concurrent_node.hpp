#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ConcurrentNode
namespace GameCore::AI::BehaviorTree {
class ConcurrentNode {
public:
    // XP2 declaration 0x26d5150
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data);
    // XP2 declaration 0x26d5160
    static unsigned int ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision);
};
}
#endif // XP2 scaffold
