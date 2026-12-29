#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
