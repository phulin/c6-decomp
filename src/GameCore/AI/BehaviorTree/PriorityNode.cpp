#include "GameCore/AI/BehaviorTree/PriorityNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

// Linux XP2 RVA 0x26db2d0
ACTION_STATE PriorityNode::Update(DecisionState & decision, NodeData & data) {
    return BT_READY;
}

// Linux XP2 RVA 0x26db2e0
unsigned int PriorityNode::ParentUpdate(ACTION_STATE & currentState, ACTION_STATE childState, unsigned int childIndex, NodeData & data, DecisionState & decision, const Manager& manager) {
    currentState = std::max({BT_SUCCESS, currentState, childState});
    if (currentState == BT_ERROR) return 0;
    if (currentState != BT_DEFERRED && (childState == BT_SUCCESS || childState == BT_RUNNING)) {
        currentState = childState;
        return decision.Jump;
    }
    return decision.LastChild == childIndex && childState != BT_READY && childState != BT_DEFERRED
        ? decision.Jump : 0;
}

} // namespace GameCore::AI::BehaviorTree
