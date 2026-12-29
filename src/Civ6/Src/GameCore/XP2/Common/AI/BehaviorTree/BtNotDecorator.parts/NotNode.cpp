#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtNotDecorator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da2f0
ACTION_STATE NotNode::Update(DecisionState &, NodeData &,
                             const GameCore::Player::Instance &,
                             BehaviorTree &) {
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26da300
unsigned int NotNode::ParentUpdate(ACTION_STATE & currentState,
                                   ACTION_STATE childState,
                                   unsigned int,
                                   NodeData &,
                                   DecisionState & decision) {
    if (childState == ACTION_STATE::BT_SUCCESS ||
        childState == ACTION_STATE::BT_RUNNING) {
        currentState = ACTION_STATE::BT_FAILURE;
    } else if (childState == ACTION_STATE::BT_FAILURE) {
        currentState = ACTION_STATE::BT_SUCCESS;
    } else {
        currentState = childState;
    }

    return decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
