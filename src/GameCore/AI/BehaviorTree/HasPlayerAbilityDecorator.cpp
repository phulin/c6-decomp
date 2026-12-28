#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/HasPlayerAbilityDecorator.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Player/Instance.hpp"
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

// Linux XP2 RVA 0x26da560
unsigned int HasPlayerAbilityDecorator::Next(unsigned int, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return decision.StartAt;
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
