#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Definition/UnitSettlement.inl"
#include "GameCore/Definition/Unit_XP2Disasters.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/AI/Operation/OperationTargetPoint.inl"
#include "GameCore/AI/Operation/OperationEnemyPlayer.inl"
#include "GameCore/Player/Instance.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/SettleActionNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/IdPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "au/GameCore/AI/BehaviorTree/SettleActionNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d9280
ACTION_STATE SettleActionNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    SettleActionData & myData = data.SettleAction;
    const Operation::Operation * op = currentTree.GetOperation();
    const IdPriorityList * settlers = myData.SettlerUnit.Get();
    myData.ChosenSettler = UINT32_MAX;

    IdList myUnits;
    if (settlers && settlers->size() > 0) {
        for (auto settler = settlers->begin(); settler != settlers->end(); ++settler) myUnits.push_back(settler->Item);
    } else {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }

    const auto & unitDefinitions = Definitions::GetUnitDefinitions();
    for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
        const Unit::Instance * unit = owner.GetUnits().Find(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        const Definition::Unit_XP2 * expansionDefinition =
            Definitions::GetUnit_XP2Definitions().Find(unit->GetDefinition()->GetTypeHash());
        if (op && unit->GetAiPlanner() &&
            !unit->GetAiPlanner()->CanReach(op->GetTargetPoint(), 1, true, 0, nullptr)) continue;

        if (unitDefinitions.At(static_cast<unsigned int>(unit->GetType()))->IsFoundCity()) {
            myData.ChosenSettler = unit->GetID();
            return ACTION_STATE::BT_SUCCESS;
        }
        if (expansionDefinition && expansionDefinition->IsCanCauseDisasters() && op) {
            if (op->GetEnemyPlayer() != PlayerTypes::NO_PLAYER) {
                myData.ChosenSettler = unit->GetID();
                return ACTION_STATE::BT_SUCCESS;
            }
            const Map::Instance * map = Context::Globals::GetMap();
            if (unit->IsOperationDisabled(Unit::Operations::XP3::SacrificeUnit::GetOperationType()))
                return ACTION_STATE::BT_FAILURE;
            if (myUnits.size() < 2) return ACTION_STATE::BT_FAILURE;
            for (auto otherIt = myUnits.begin(); otherIt != myUnits.end(); ++otherIt) {
                if (it == otherIt) continue;
                const Unit::Instance * other = owner.GetUnits().Find(*otherIt);
                if (other && !other->IsDelayedDeath() && other->IsCombat() &&
                    map->GetPlotDistance(other->GetLocation(), unit->GetLocation()) <= 1) {
                    myData.ChosenSettler = unit->GetID();
                    return ACTION_STATE::BT_SUCCESS;
                }
            }
            return ACTION_STATE::BT_RUNNING;
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26d9620
void SettleActionNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    SettleActionData & myData = data.SettleAction;
    const Operation::Operation * op = currentTree.GetOperation();
    if (player.IsHuman()) return;
    if (myData.ChosenSettler == UINT32_MAX) return;
    Unit::Instance * settler = player.GetUnits().Find(myData.ChosenSettler);
    if (!settler || settler->IsDelayedDeath()) return;

    if (settler->GetDefinition()->IsFoundCity()) {
        Unit::Operations::Request request;
        Unit::Operations::FoundCity::MakeRequest(settler->GetComponentID(), &request);
        Unit::Operations::Manager::Edit().Add(settler, request, Unit::Operations::USE_REQUEST);
    } else if (op->GetEnemyPlayer() != PlayerTypes::NO_PLAYER) {
        Unit::Operations::Request request;
        Unit::Operations::XP3::CauseDisaster::MakeRequest(settler->GetComponentID(), &request);
        Unit::Operations::Manager::Edit().Add(settler, request, Unit::Operations::USE_REQUEST);
    } else {
        IdList myUnits;
        player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        const Map::Instance * map = Context::Globals::GetMap();
        for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
            if (*it == myData.ChosenSettler) continue;
            const Unit::Instance * unit = player.GetUnits().Find(*it);
            if (unit && !unit->IsDelayedDeath() && unit->IsCombat() &&
                map->GetPlotDistance(unit->GetLocation(), settler->GetLocation()) <= 1) {
                Unit::Operations::Request request;
                Unit::Operations::XP3::SacrificeUnit::MakeRequest(unit->GetLocation(), &request);
                Unit::Operations::Manager::Edit().Add(settler, request, Unit::Operations::USE_REQUEST);
                break;
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
