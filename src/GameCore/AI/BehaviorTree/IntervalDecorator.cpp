#include "GameCore/AI/BehaviorTree/IntervalDecorator.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/IntervalDecorator.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da700
unsigned int IntervalDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
}

// Linux XP2 RVA 0x26da780
unsigned int IntervalDecorator::ParentUpdate(ACTION_STATE & currentState,
                                             ACTION_STATE childState,
                                             unsigned int,
                                             NodeData & data,
                                             DecisionState & decision) {
    IntervalData & myData = data.Interval;
    if (childState == ACTION_STATE::BT_RUNNING) {
        myData.LastGoodUpdate = Context::Globals::GetGame()->GetCurrentGameTurn();
    }
    currentState = childState;
    return decision.Jump;
}

// Linux XP2 RVA 0x26da710
ACTION_STATE IntervalDecorator::Update(DecisionState & decision,
                                       NodeData & data,
                                       const GameCore::Player::Instance &,
                                       BehaviorTree &) {
    IntervalData & myData = data.Interval;
    if (myData.IntervalDuration.Get() == nullptr) return ACTION_STATE::BT_ERROR;

    int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (currentTurn >= 2 && myData.LastGoodUpdate > 0 &&
        myData.LastGoodUpdate + *myData.IntervalDuration.Get() > currentTurn) {
        decision.StartAt = decision.Jump;
        return ACTION_STATE::BT_SUCCESS;
    }

    decision.StartAt = decision.FirstChild;
    return ACTION_STATE::BT_READY;
}

} // namespace GameCore::AI::BehaviorTree
