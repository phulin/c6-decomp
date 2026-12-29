#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtConcurrentNode.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "au/GameCore/AI/BehaviorTree/ConcurrentNode.cpp.h"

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

    if (childState != ACTION_STATE::BT_FAILURE) {
        myData.LastChildIndex = childIndex;
        if (myData.ExitOnSuccess.Get() != nullptr && *myData.ExitOnSuccess.Get() &&
            childState == ACTION_STATE::BT_SUCCESS) {
            forceExit = true;
            currentState = childState;
        } else {
            currentState = std::max(currentState, childState);
        }
    } else {
        if (maxFailures != nullptr &&
            (myData.LastChildIndex >= childIndex ||
             (myData.CurrentFailures += 1u) < *maxFailures)) {
            currentState = std::max(currentState, ACTION_STATE::BT_SUCCESS);
        } else {
            currentState = std::max(currentState, ACTION_STATE::BT_FAILURE);
        }
    }

    if (currentState == ACTION_STATE::BT_FAILURE ||
        currentState == ACTION_STATE::BT_ERROR ||
        (decision.LastChild == childIndex && childState != ACTION_STATE::BT_READY) ||
        forceExit) {
        return decision.Jump;
    }
    return 0;
}

} // namespace GameCore::AI::BehaviorTree
