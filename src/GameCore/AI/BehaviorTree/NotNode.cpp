#include "GameCore/AI/BehaviorTree/NotNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

// Linux XP2 RVA 0x26da2f0
ACTION_STATE NotNode::Update(DecisionState & decision, NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    return BT_READY;
}

// Linux XP2 RVA 0x26da300
unsigned int NotNode::ParentUpdate(ACTION_STATE & currentState, ACTION_STATE childState, unsigned int childIndex, NodeData & data, DecisionState & decision, const Manager& manager) {
    if (childState == BT_SUCCESS || childState == BT_RUNNING) currentState = BT_FAILURE;
    else currentState = childState == BT_FAILURE ? BT_SUCCESS : childState;
    return decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
