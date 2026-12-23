#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/IsAtWarNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/IsAtWarData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6350
ACTION_STATE IsAtWarNode::Update(NodeData & data, ACTION_STATE, bool,
                                 const GameCore::Player::Instance & owner,
                                 BehaviorTree & currentTree) {
    IsAtWarData & myData = data.IsAtWar;

    const int * count = myData.MinimumNeeded.Get();
    const int minNumberNeeded = count ? *myData.MinimumNeeded.Get() : 1;

    const bool includeBarbarians =
        myData.IncludeBarbarians.Get() && *myData.IncludeBarbarians.Get();

    bool withOpTarget =
        myData.WithOperationTarget.Get() && *myData.WithOperationTarget.Get();

    // XP2 checks the +0x30 SkipMinors binding, then reads +0x20 WithOperationTarget.
    bool skipMinors = false;
    if (myData.SkipMinors.Get()) skipMinors = *myData.WithOperationTarget.Get();

    const GameCore::AI::Operation::Operation * operation = currentTree.GetOperation();
    if (withOpTarget && !operation) return ACTION_STATE::BT_ERROR;

    const GameCore::PlayerTypes neededPlayer = withOpTarget
        ? operation->GetEnemyPlayer()
        : static_cast<GameCore::PlayerTypes>(-1);

    myData.CurrentWars = 0;
    if (skipMinors && operation &&
        !GameCore::Player::Manager::GetInstance().IsMajor(operation->GetEnemyPlayer()))
        return ACTION_STATE::BT_SUCCESS;

    for (GameCore::PlayerTypes i : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (i == owner.GetID() ||
            (GameCore::Player::Manager::GetInstance().IsBarbarian(i) && !includeBarbarians))
            continue;
        if (!owner.IsAtWarWith(i)) continue;

        if (i == neededPlayer) withOpTarget = false;
        if (!withOpTarget && ++myData.CurrentWars >= minNumberNeeded)
            return ACTION_STATE::BT_SUCCESS;
    }

    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
