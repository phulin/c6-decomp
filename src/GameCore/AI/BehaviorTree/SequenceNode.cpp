#include "GameCore/AI/BehaviorTree/SequenceNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

// Linux XP2 RVA 0x26dcc60
ACTION_STATE SequenceNode::Update(DecisionState & decision, NodeData & data) {
    return BT_READY;
}

// Linux XP2 RVA 0x26dcc70
unsigned int SequenceNode::Next(unsigned int current, const DecisionState & decision) {
    return decision.StartAt > current ? decision.StartAt : current + 1;
}

// Linux XP2 RVA 0x26dcc80
unsigned int SequenceNode::ParentUpdate(ACTION_STATE & currentState, ACTION_STATE childState, unsigned int index, NodeData & data, DecisionState & decision, const Manager& manager) {
    currentState = std::max({BT_SUCCESS, currentState, childState});
    if (currentState != BT_DEFERRED && currentState >= BT_RUNNING) {
        decision.StartAt = currentState == BT_RUNNING ? index : decision.FirstChild;
        return decision.Jump;
    }
    if (childState == BT_READY || decision.LastChild != index) return 0;
    if (currentState == BT_SUCCESS) decision.StartAt = decision.FirstChild;
    return decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
