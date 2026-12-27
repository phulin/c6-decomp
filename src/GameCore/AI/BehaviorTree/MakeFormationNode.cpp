#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/MakeFormationNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/MakeFormationData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/Commands/EnterFormation.hpp"
#include "GameCore/Unit/Commands/ExitFormation.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/IdList.hpp"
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
