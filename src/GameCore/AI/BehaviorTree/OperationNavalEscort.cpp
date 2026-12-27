#include "GameCore/Player/Instance.inl"
#include "GameCore/AI/Operation/OperationTargetPoint.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/OperationNavalEscort.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NavalEscortEvaluator.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/Commands/EnterFormation.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/InstanceArray.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "au/GameCore/AI/BehaviorTree/OperationNavalEscort.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fcfa0
ACTION_STATE OperationNavalEscort::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    OperationNavalEscortData & myData = data.OperationNavalEscort;
    Operation::Operation * op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;

    myData.EscortsNeeded = 0;
    myData.EscortsRecruited = 0;
    int extraLandUnits = 0;
    Unit::InstanceArray formationUnits;
    for (const Operation::OperationTeam & team : *op) {
        for (const unsigned int & unitId : team) {
            const Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath()) continue;
            if (unit->GetDomain() == DomainTypes::DOMAIN_LAND && unit->IsEmbarked()) {
                unit->GetFormation()->GetUnits(&formationUnits);
                int landUnits = 0;
                int seaUnits = 0;
                for (const Unit::Instance * member : formationUnits) {
                    if (member->GetDomain() == DomainTypes::DOMAIN_LAND) ++landUnits;
                    else if (member->GetDomain() == DomainTypes::DOMAIN_SEA) ++seaUnits;
                }
                if (seaUnits == 0) {
                    ++myData.EscortsNeeded;
                    if (landUnits > 1) extraLandUnits += landUnits - 1;
                }
            } else if (unit->GetDomain() == DomainTypes::DOMAIN_SEA && unit->GetFormation()->GetUnitCount() == 1) {
                --myData.EscortsNeeded;
            }
        }
    }

    myData.EscortsNeeded -= extraLandUnits;
    if (myData.EscortsNeeded > 0) {
        IdList myUnits;
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        const int unitsBefore = myUnits.size();
        NavalEscortEvaluator evaluator(myData.EscortsNeeded, op->GetTargetPoint(), -1);
        owner.GetAiControlManager().RecruitUnits(currentTree.GetRecruitPriority(), currentTree.GetControlId(), &evaluator,
                                                 currentTree.GetPresentValue().AsInt(), false);
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        myData.EscortsRecruited = myUnits.size() - unitsBefore;
    }
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26fd370
void OperationNavalEscort::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    OperationNavalEscortData & myData = data.OperationNavalEscort;
    const Operation::OPERATION_POINTS movePoint = myData.MovePosition.Get()
        ? static_cast<Operation::OPERATION_POINTS>(*myData.MovePosition.Get()) : Operation::OP_TARGET_POSITION;
    const Map::Instance * map = Context::Globals::GetMap();
    const Operation::Operation * op = currentTree.GetOperation();
    if (player.IsHuman()) return;

    const PlotCoord & target = op->begin()->GetOpPosition(movePoint);
    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> freeEscorts;
    freeEscorts.reserve(myUnits.size());
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> busyEscorts;
    busyEscorts.reserve(myUnits.size());
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> unescorted;
    unescorted.reserve(myUnits.size());

    bool needsEscort = false;
    for (const unsigned int & unitId : myUnits) {
        Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetDomain() == DomainTypes::DOMAIN_SEA) {
            if (unit->GetFormation()->GetUnitCount() > 1) busyEscorts.push_back(unit);
            else freeEscorts.push_back(unit);
        } else if (unit->GetDomain() == DomainTypes::DOMAIN_LAND && unit->IsEmbarked()) {
            if (unit->GetFormation()->GetDomain() != DomainTypes::DOMAIN_SEA) {
                needsEscort = true;
                if (unit->GetFormation()->GetDomain() != DomainTypes::DOMAIN_SEA) unescorted.push_back(unit);
            }
        }
    }
    if (!needsEscort) {
        for (const auto & unit : freeEscorts) unit->SetAiController(UINT32_MAX);
    }

    for (const auto & unit : busyEscorts) {
        if (unit->GetMovesRemaining() > FixedPoint(0)) {
            Unit::Operations::Request request = Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            if (unit->GetFormation()->GetUnitCount() == 1 && unit->GetMovesRemaining() > FixedPoint(0))
                freeEscorts.push_back(unit);
        }
    }

    for (const auto & unit : unescorted) {
        int escortDistance = 0;
        Unit::Instance * escort = nullptr;
        for (const auto & candidate : freeEscorts) {
            const int distance = map->GetPlotDistance(unit->GetLocation(), candidate->GetLocation());
            if (!escort || distance < escortDistance) {
                escort = candidate;
                escortDistance = distance;
            }
        }
        if (escort) {
            Unit::Operations::Request request =
                Unit::Operations::MoveTo::MakeRequest(unit->GetLocation().x, unit->GetLocation().y, 0);
            Unit::Operations::Manager::Edit().Add(escort, request, Unit::Operations::USE_REQUEST);
            if (escort->GetLocation() == unit->GetLocation()) {
                Unit::Commands::Request enterFormation;
                Unit::Commands::EnterFormation::MakeRequests(escort->GetComponentID(), &enterFormation);
                if (Unit::Commands::Manager::Edit().CanStart(escort, enterFormation, false, nullptr))
                    Unit::Commands::Manager::Edit().Execute(escort, enterFormation);
            }
            if (unit->GetFormation()->GetMovesRemaining() > FixedPoint(0)) {
                if (unit->GetLocation() != escort->GetLocation()) {
                    request = Unit::Operations::MoveTo::MakeRequest(escort->GetLocation().x, escort->GetLocation().y, 8);
                    Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                    if (escort->GetLocation() == unit->GetLocation()) {
                        Unit::Commands::Request enterFormation;
                        Unit::Commands::EnterFormation::MakeRequests(unit->GetComponentID(), &enterFormation);
                        if (Unit::Commands::Manager::Edit().CanStart(unit, enterFormation, false, nullptr))
                            Unit::Commands::Manager::Edit().Execute(unit, enterFormation);
                    }
                }
                request = Unit::Operations::MoveTo::MakeRequest(
                    target.x, target.y, unit->GetFormation()->GetDomain() == DomainTypes::DOMAIN_SEA ? 0 : 8);
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
