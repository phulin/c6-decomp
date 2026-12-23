#include "GameCore/AI/BehaviorTree/ConcurrentNode.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.inl"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d5150
ACTION_STATE ConcurrentNode::Update(DecisionState&, NodeData& data) {
    ConcurrentNodeData& myData = data.ConcurrentNode;
    myData.CurrentFailures = myData.LastChildIndex = 0;
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26d5160
unsigned int ConcurrentNode::ParentUpdate(ACTION_STATE& currentState,
                                          ACTION_STATE childState,
                                          unsigned int childIndex,
                                          NodeData& data,
                                          DecisionState& decision) {
    ConcurrentNodeData& myData = data.ConcurrentNode;
    int* maxFailures = myData.MaxFailures.Get();
    bool forceExit = false;

    if (childState == ACTION_STATE::BT_FAILURE) {
        bool failed = maxFailures == nullptr;
        if (maxFailures != nullptr && myData.LastChildIndex < childIndex) {
            myData.CurrentFailures = static_cast<int>(
                static_cast<unsigned int>(myData.CurrentFailures) + 1);
            failed = myData.CurrentFailures >= *maxFailures;
        }
        currentState = std::max(currentState, failed
            ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS);
    } else {
        myData.LastChildIndex = childIndex;
        forceExit = myData.ExitOnSuccess.Get() != nullptr &&
                    *myData.ExitOnSuccess.Get() &&
                    childState == ACTION_STATE::BT_SUCCESS;
        currentState = forceExit ? childState : std::max(currentState, childState);
    }

    if (currentState == ACTION_STATE::BT_FAILURE ||
        currentState == ACTION_STATE::BT_ERROR || forceExit ||
        (decision.LastChild == childIndex && childState != ACTION_STATE::BT_READY)) {
        return decision.Jump;
    }
    return 0;
}

} // namespace GameCore::AI::BehaviorTree
