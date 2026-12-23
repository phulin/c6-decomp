#include "GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"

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
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const bool isMinimumTurns = data.TurnLimit.TurnLimitIsMinimum.Get() &&
                                *data.TurnLimit.TurnLimitIsMinimum.Get();

    if (isMinimumTurns) {
        const int startTurn = data.TurnLimit.NumTurns;
        const int * turnLimit = data.TurnLimit.TurnLimit.Get();
        if (childState != ACTION_STATE::BT_FAILURE &&
            childState != ACTION_STATE::BT_ERROR) {
            if (currentTurn - startTurn <= *turnLimit) {
                currentState = ACTION_STATE::BT_RUNNING;
                return childState == ACTION_STATE::BT_READY ? 0 : decision.Jump;
            }
        }
    }

    if (childState == ACTION_STATE::BT_RUNNING) {
        const int numTurnsRunning = currentTurn - data.TurnLimit.NumTurns;
        if (numTurnsRunning >= GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                *data.TurnLimit.TurnLimit.Get())) {
            if (data.TurnLimit.FailAtLimit.Get()) {
                currentState = *data.TurnLimit.FailAtLimit.Get()
                    ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS;
            } else {
                currentState = ACTION_STATE::BT_FAILURE;
            }
        } else {
            currentState = childState;
        }
    } else {
        currentState = childState;
    }

    return childState == ACTION_STATE::BT_READY ? 0 : decision.Jump;
}

} // namespace GameCore::AI::BehaviorTree
