#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtMoveUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "au/GameCore/AI/BehaviorTree/MakeFormationNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d9c50
ACTION_STATE MakeFormationNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    MakeFormationData & myData = data.MakeFormation;
    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Operation::Operation * const op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_ERROR;

    bool destroyFormation = false;
    if (myData.DestroyFormation.Get()) destroyFormation = *myData.DestroyFormation.Get();
    if (destroyFormation) return ACTION_STATE::BT_SUCCESS;

    uint combatTag = UINT32_MAX;
    if (myData.CombatUnitTag.Get()) {
        combatTag = Utilities::MakeHash(myData.CombatUnitTag.Get()->c_str());
    }
    uint civilianTag = UINT32_MAX;
    if (myData.CivilianUnitTag.Get()) {
        civilianTag = Utilities::MakeHash(myData.CivilianUnitTag.Get()->c_str());
    }
    uint supportTag = UINT32_MAX;
    if (myData.SupportUnitTag.Get()) {
        supportTag = Utilities::MakeHash(myData.SupportUnitTag.Get()->c_str());
    }
    uint navalTag = UINT32_MAX;
    if (myData.NavalUnitTag.Get()) {
        navalTag = Utilities::MakeHash(myData.NavalUnitTag.Get()->c_str());
    }

    return op->MatchUnitsForFormation(-1, combatTag, civilianTag, supportTag, navalTag)
        ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26d9e20
void MakeFormationNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    MakeFormationData & myData = data.MakeFormation;
    Operation::Operation * op = currentTree.EditOperation();
    if (player.IsHuman()) return;

    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    bool destroyFormation = myData.DestroyFormation.Get() ? *myData.DestroyFormation.Get() : false;
    if (destroyFormation) {
        Unit::Commands::Request exitFormation;
        Unit::Commands::ExitFormation::MakeRequests(&exitFormation);
        for (unsigned int unitId : myUnits) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (unit->GetFormation()->GetUnitCount() > 1 &&
                Unit::Commands::Manager::Edit().CanStart(unit, exitFormation, false, nullptr)) {
                Unit::Commands::Manager::Edit().Start(unit, exitFormation);
            }
        }
    } else {
        IDType unitPair = UINT32_MAX;
        PlotCoord formationLocation;
        for (unsigned int unitId : myUnits) {
            if (op->DoesUnitNeedFormation(unitId, unitPair, formationLocation)) {
                Unit::Instance * unit = player.GetUnits().Find(unitId);
                if (unit->GetLocation() != formationLocation) {
                    unit->SetProcessedTurn(true);
                    Unit::Operations::Manager::Edit().Add(
                        unit, Unit::Operations::MoveTo::MakeRequest(
                            formationLocation.x, formationLocation.y, 0), Unit::Operations::USE_REQUEST);
                }

                Unit::Instance * partner = player.GetUnits().Find(unitPair);
                if (partner->GetLocation() != unit->GetLocation()) {
                    partner->SetProcessedTurn(true);
                    PlotCoord unitLocation(unit->GetLocation());
                    Unit::Operations::Manager::Edit().Add(
                        partner, Unit::Operations::SwapUnits::MakeRequest(
                            unitLocation.x, unitLocation.y, 0), Unit::Operations::USE_REQUEST);
                    Unit::Operations::Manager::Edit().Add(
                        partner, Unit::Operations::MoveTo::MakeRequest(
                            unitLocation.x, unitLocation.y, 0), Unit::Operations::USE_REQUEST);
                }

                if (unit->GetLocation() == partner->GetLocation()) {
                    Unit::Commands::Request enterFormation;
                    if (Unit::Commands::EnterFormation::MakeRequests(
                            player.GetID(), unitPair, &enterFormation) &&
                        Unit::Commands::Manager::Edit().CanStart(unit, enterFormation, false, nullptr)) {
                        Unit::Commands::Manager::Edit().Start(unit, enterFormation);
                    }
                }
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
