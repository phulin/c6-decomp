#include "GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/TurnLimitDecorator.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da800
ACTION_STATE TurnLimitDecorator::Update(DecisionState &, NodeData & data,
                                        const GameCore::Player::Instance &,
                                        BehaviorTree &) {
    if (!data.TurnLimit.TurnLimit.Get()) return ACTION_STATE::BT_ERROR;
    if (!data.TurnLimit.NumTurns)
        data.TurnLimit.NumTurns = Context::Globals::GetGame()->GetCurrentGameTurn();
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26da840
unsigned int TurnLimitDecorator::ParentUpdate(ACTION_STATE & currentState,
                                               ACTION_STATE childState,
                                               unsigned int,
                                               NodeData & data,
                                               DecisionState & decision) {
    TurnLimitData & myData = data.TurnLimit;
    int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    bool isMinimumTurns = myData.TurnLimitIsMinimum.Get() != nullptr &&
                          *myData.TurnLimitIsMinimum.Get();
    int numTurnsRunning = currentTurn - myData.NumTurns;
    if (isMinimumTurns && numTurnsRunning <= *myData.TurnLimit.Get() &&
        childState != ACTION_STATE::BT_FAILURE && childState != ACTION_STATE::BT_ERROR) {
        currentState = ACTION_STATE::BT_RUNNING;
    } else if (childState == ACTION_STATE::BT_RUNNING &&
               currentTurn - myData.NumTurns >= GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                   *myData.TurnLimit.Get())) {
        if (myData.FailAtLimit.Get() == nullptr || *myData.FailAtLimit.Get()) {
            currentState = ACTION_STATE::BT_FAILURE;
        } else {
            currentState = ACTION_STATE::BT_SUCCESS;
        }
    } else {
        currentState = childState;
    }

    if (childState == ACTION_STATE::BT_READY) return 0;
    return decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
