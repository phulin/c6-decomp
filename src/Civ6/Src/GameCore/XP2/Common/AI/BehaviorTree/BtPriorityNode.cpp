#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtPriorityNode.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26db2d0
ACTION_STATE PriorityNode::Update(DecisionState&, NodeData&) {
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26db2e0
unsigned int PriorityNode::ParentUpdate(ACTION_STATE& currentState,
                                        ACTION_STATE childState,
                                        unsigned int childIndex,
                                        NodeData&,
                                        DecisionState& decision) {
    currentState = std::max(childState, std::max(ACTION_STATE::BT_SUCCESS, currentState));
    const int state = static_cast<int>(currentState) & 0x7fffffff;
    if (state == static_cast<int>(ACTION_STATE::BT_ERROR)) return 0;

    if (state != static_cast<int>(ACTION_STATE::BT_DEFERRED) &&
        (childState == ACTION_STATE::BT_SUCCESS || childState == ACTION_STATE::BT_RUNNING)) {
        currentState = childState;
        return decision.Jump;
    }

    if (childIndex != decision.LastChild || childState == ACTION_STATE::BT_READY ||
        childState == ACTION_STATE::BT_DEFERRED) {
        return 0;
    }
    return decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
