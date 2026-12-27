#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/IsAtWarNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/IsAtWarData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/BehaviorTree/IsAtWarNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6350
ACTION_STATE IsAtWarNode::Update(NodeData & data, ACTION_STATE, bool,
                                 const GameCore::Player::Instance & owner,
                                 BehaviorTree & currentTree) {
    IsAtWarData & myData = data.IsAtWar;

    int minNumberNeeded = myData.MinimumNeeded.Get() != nullptr ? *myData.MinimumNeeded.Get() : 1;
    bool includeBarbarians = myData.IncludeBarbarians.Get() != nullptr && *myData.IncludeBarbarians.Get();
    bool withOpTarget = myData.WithOperationTarget.Get() != nullptr && *myData.WithOperationTarget.Get();

    // XP2 checks the SkipMinors binding, then reads WithOperationTarget.
    bool skipMinors = myData.SkipMinors.Get() != nullptr && *myData.WithOperationTarget.Get();

    const GameCore::AI::Operation::Operation * const operation = currentTree.GetOperation();
    if (withOpTarget && operation == nullptr) return ACTION_STATE::BT_ERROR;

    GameCore::PlayerTypes neededPlayer = withOpTarget
        ? operation->GetEnemyPlayer() : GameCore::PlayerTypes::NO_PLAYER;

    myData.CurrentWars = 0;
    if (skipMinors && operation &&
        !GameCore::Player::Manager::GetInstance().IsMajor(operation->GetEnemyPlayer()))
        return ACTION_STATE::BT_SUCCESS;

    for (GameCore::PlayerTypes i : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (i != owner.GetID() &&
            (!GameCore::Player::Manager::GetInstance().IsBarbarian(i) || includeBarbarians) &&
            owner.IsAtWarWith(i)) {
            if (i == neededPlayer) withOpTarget = false;
            if (!withOpTarget && ++myData.CurrentWars >= minNumberNeeded)
                return ACTION_STATE::BT_SUCCESS;
        }
    }

    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
