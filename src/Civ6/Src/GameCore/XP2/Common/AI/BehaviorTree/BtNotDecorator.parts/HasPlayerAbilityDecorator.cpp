#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtNotDecorator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/BehaviorTree/HasPlayerAbilityDecorator.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26da570
ACTION_STATE HasPlayerAbilityDecorator::Update(DecisionState & decision, NodeData & data,
                                                const GameCore::Player::Instance & owner,
                                                BehaviorTree &) {
    HasPlayerAbilityData & myData = data.HasPlayerAbility;

    ACTION_STATE failState = ACTION_STATE::BT_SUCCESS;
    if (myData.FailIfNone.Get())
        failState = *myData.FailIfNone.Get() ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_SUCCESS;

    myData.HasPassed = false;
    if (myData.BuildersMakeWonders.Get() && *myData.BuildersMakeWonders.Get() &&
        owner.GetUnitModifiedWonderPercent() <= 0) {
        decision.StartAt = decision.Jump;
        return failState;
    }
    if (myData.BuildersMakeDistricts.Get() && *myData.BuildersMakeDistricts.Get() &&
        owner.GetUnitModifiedDistrictPercent() <= 0) {
        decision.StartAt = decision.Jump;
        return failState;
    }

    decision.StartAt = decision.FirstChild;
    myData.HasPassed = true;
    return ACTION_STATE::BT_READY;
}

// Linux XP2 RVA 0x26da630
unsigned int HasPlayerAbilityDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState & decision) {
    if (childState != ACTION_STATE::BT_READY) {
        currentState = childState;
        return decision.Jump;
    }
    return 0;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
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
    if (currentTurn > 1 && myData.LastGoodUpdate > 0 &&
        myData.LastGoodUpdate + *myData.IntervalDuration.Get() > currentTurn) {
        decision.StartAt = decision.Jump;
        return ACTION_STATE::BT_SUCCESS;
    }

    decision.StartAt = decision.FirstChild;
    return ACTION_STATE::BT_READY;
}

} // namespace GameCore::AI::BehaviorTree

#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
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
