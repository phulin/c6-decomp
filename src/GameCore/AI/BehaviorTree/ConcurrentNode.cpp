#include "GameCore/AI/BehaviorTree/ConcurrentNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

// Linux XP2 RVA 0x26d5150
ACTION_STATE ConcurrentNode::Update(DecisionState & decision, NodeData & data) {
    auto& concurrent = data.get<ConcurrentNodeData>();
    concurrent.CurrentFailures = 0;
    concurrent.LastChildIndex = 0;
    return BT_READY;
}

// Linux XP2 RVA 0x26d5160
unsigned int ConcurrentNode::ParentUpdate(ACTION_STATE & currentState, ACTION_STATE childState, unsigned int childIndex, NodeData & data, DecisionState & decision, const Manager& manager) {
    auto& concurrent = data.get<ConcurrentNodeData>();
    const auto* limit = concurrent.MaxFailures.Get();
    bool exit = false;
    if (childState == BT_FAILURE) {
        bool failed = !limit;
        if (limit && concurrent.LastChildIndex < childIndex) {
            concurrent.CurrentFailures = static_cast<int>(static_cast<unsigned>(concurrent.CurrentFailures) + 1);
            failed = concurrent.CurrentFailures >= *limit;
        }
        currentState = std::max(currentState, failed ? BT_FAILURE : BT_SUCCESS);
    } else {
        concurrent.LastChildIndex = childIndex;
        const auto* stop = concurrent.ExitOnSuccess.Get();
        exit = stop && *stop && childState == BT_SUCCESS;
        currentState = exit ? BT_SUCCESS : std::max(currentState, childState);
    }
    if (currentState == BT_FAILURE || currentState == BT_ERROR || exit ||
        (decision.LastChild == childIndex && childState != BT_READY)) return decision.Jump;
    return 0;
}

} // namespace GameCore::AI::BehaviorTree
