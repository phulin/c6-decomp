#include "GameCore/AI/Operation/OperationTargetPoint.inl"
#include "GameCore/AI/Operation/OperationEnemyPlayer.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/OperationDiplomacy.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.inl"
#include "au/GameCore/AI/BehaviorTree/OperationDiplomacy.cpp.h"

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fe4c0
ACTION_STATE OperationDiplomacy::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    DiplomacyData & myData = data.Diplomacy;
    const Operation::Operation * op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_ERROR;
    if (!myData.DesiresDenouncement.Get() && !myData.HasDenounced.Get() &&
        !myData.DesiresWarDeclaration.Get() && !myData.IsAtWar.Get())
        return ACTION_STATE::BT_ERROR;

    const PlayerTypes enemy = op->GetEnemyPlayer();
    if (enemy == PlayerTypes::NO_PLAYER) return ACTION_STATE::BT_ERROR;

    // XP2 succeeds here when the enemy has not been denounced yet.
    if (myData.HasDenounced.Get() && *myData.HasDenounced.Get() && !owner.GetDiplomacy().HasDenounced(enemy))
        return ACTION_STATE::BT_SUCCESS;
    if (myData.IsAtWar.Get() && *myData.IsAtWar.Get() && !owner.GetDiplomacy().IsAtWarWith(enemy))
        return ACTION_STATE::BT_FAILURE;
    if (!myData.Contract.Get()) return ACTION_STATE::BT_SUCCESS;

    if (myData.DesiresDenouncement.Get() && *myData.DesiresDenouncement.Get()) {
        if (owner.GetDiplomacy().HasDenounced(enemy) || owner.IsAtWarWith(enemy)) return ACTION_STATE::BT_SUCCESS;
        return ACTION_STATE::BT_SUCCESS;
    }
    if (myData.DesiresWarDeclaration.Get() && *myData.DesiresWarDeclaration.Get())
        return owner.IsAtWarWith(enemy) ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26fe750
void OperationDiplomacy::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    DiplomacyData & myData = data.Diplomacy;
    const PlayerTypes enemy = currentTree.EditOperation()->GetEnemyPlayer();
    if (player.IsHuman()) return;

    DiplomaticActions action = DiplomaticActions(-1);
    if (myData.DesiresDenouncement.Get() && *myData.DesiresDenouncement.Get()) {
        if (player.GetDiplomacy().HasDenounced(enemy) || player.GetDiplomacy().IsAtWarWith(enemy)) return;
        action = INDEX_DIPLOACTION_DENOUNCE;
    }
    if (myData.DesiresWarDeclaration.Get() && *myData.DesiresWarDeclaration.Get()) {
        currentTree.EditOperation()->SetWarReady(true);
        if (player.GetDiplomacy().IsAtWarWith(enemy)) return;
        action = INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
    }
    if (action == DiplomaticActions(-1)) return;
    if (!myData.Contract.Get() &&
        currentTree.GetContract(*myData.Contract.Get()).As<Control::DiplomaticActionContract>()) {
        auto contract = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(
            Control::ContractType::DiplomaticAction);
        if (!contract.As<Control::DiplomaticActionContract>()) return;

        const int priority = myData.PresentValue.Get() ? *myData.PresentValue.Get() : 0;
        contract = contract.As<Control::DiplomaticActionContract>()->Initialize(player.GetID(), currentTree.EditOperation()->GetEnemyPlayer(), action,
                                                  currentTree.GetControlId(), priority);
        player.GetAiControlManager().SubmitContract(contract);
        currentTree.ManageContract(contract);
        if (myData.Contract.Get()) *myData.Contract.Get() = contract.As<Control::DiplomaticActionContract>()->GetId();
    }
}

} // namespace GameCore::AI::BehaviorTree
