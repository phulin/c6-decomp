#include "GameCore/AI/BehaviorTree/SequenceNode.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dcc60
ACTION_STATE SequenceNode::Update(DecisionState&, NodeData&) {
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26dcc70
unsigned int SequenceNode::Next(unsigned int current, const DecisionState& decision) {
    return decision.StartAt > current ? decision.StartAt : current + 1;
}

// Linux XP2 RVA 0x26dcc80
unsigned int SequenceNode::ParentUpdate(ACTION_STATE& currentState,
                                        ACTION_STATE childState,
                                        unsigned int index,
                                        NodeData&,
                                        DecisionState& decision) {
    currentState = std::max(std::max(ACTION_STATE::BT_SUCCESS, currentState),
                            childState);
    if (currentState != ACTION_STATE::BT_DEFERRED &&
        currentState >= ACTION_STATE::BT_RUNNING) {
        if (currentState == ACTION_STATE::BT_RUNNING) {
            decision.StartAt = index;
        } else {
            decision.StartAt = decision.FirstChild;
        }
        return decision.Jump;
    }

    if (decision.LastChild == index && childState != ACTION_STATE::BT_READY) {
        if (currentState == ACTION_STATE::BT_SUCCESS) {
            decision.StartAt = decision.FirstChild;
        }
        return decision.Jump;
    }
    return 0;
}

} // namespace GameCore::AI::BehaviorTree
