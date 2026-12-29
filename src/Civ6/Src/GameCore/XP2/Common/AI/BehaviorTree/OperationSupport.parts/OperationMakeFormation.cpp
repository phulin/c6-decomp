#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormArmy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormCorps.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "au/GameCore/AI/BehaviorTree/OperationMakeFormation.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fc9a0
ACTION_STATE OperationMakeFormation::Update(NodeData &, const Player::Instance &, BehaviorTree & currentTree) {
    if (!currentTree.GetOperation()) return ACTION_STATE::BT_ERROR;
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26fc9d0
void OperationMakeFormation::Execute(NodeData &, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    const Map::Instance * map = Context::Globals::GetMap();
    const Operation::Operation * op = currentTree.GetOperation();
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);

    for (const Operation::OperationTeam & team : *op) {
        for (const unsigned int & unitId : team) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || !unit->IsCombat()) continue;
            if (!(unit->GetMovesRemaining() > FixedPoint(0))) continue;
            if (unit->GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) continue;
            if (!Rules::Units::Get().CanFormMilitaryFormation(
                    player.GetID(), unit->GetDomain(),
                    unit->GetMilitaryFormation() == MilitaryFormationTypes::STANDARD_MILITARY_FORMATION
                        ? MilitaryFormationTypes::CORPS_MILITARY_FORMATION
                        : MilitaryFormationTypes::ARMY_MILITARY_FORMATION,
                    nullptr)) continue;

            PlotCoord bestLocation;
            int bestDistance = -1;
            for (const unsigned int & otherId : team) {
                if (otherId != unitId) {
                    const Unit::Instance * other = player.GetUnits().Find(otherId);
                    if (other && other->GetType() == unit->GetType() &&
                        other->GetMilitaryFormation() <= unit->GetMilitaryFormation()) {
                        const int distance = map->GetPlotDistance(unit->GetLocation(), other->GetLocation());
                        if (bestDistance < 0 || distance < bestDistance) {
                            bestLocation = other->GetLocation();
                            bestDistance = distance;
                        }
                    }
                }
            }
            if (!bestLocation.IsValid()) continue;

            if (bestDistance >= 2) {
                PlotCoord goal;
                PlotCoord startPos = unit->GetLocation();
                if (unit->GetAiPlanner()->CanReach(bestLocation, 2, false, 1, &goal) && goal.IsValid()) {
                    Unit::Operations::Request request = Unit::Operations::MoveTo::MakeRequest(goal.x, goal.y, 0);
                    Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                    log->Message("%d, %d, %s, Operation Make Formation MOVE, %d %d, %d %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                                 op->GetOpDef().OpName.c_str(), startPos.x, startPos.y,
                                 unit->GetLocation().x, unit->GetLocation().y);
                }
                if (map->GetPlotDistance(unit->GetLocation(), bestLocation) == 1) {
                    Unit::Commands::Request request;
                    if (unit->GetMilitaryFormation() == MilitaryFormationTypes::STANDARD_MILITARY_FORMATION) {
                        Unit::Commands::FormCorps::MakeRequests(player.GetID(), unit->GetID(), &request);
                        log->Message("%d, %d, %s, Operation Make Formation FORM CORPS",
                                     Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                                     op->GetOpDef().OpName.c_str());
                    } else {
                        Unit::Commands::FormArmy::MakeRequests(player.GetID(), unit->GetID(), &request);
                        log->Message("%d, %d, %s, Operation Make Formation FORM ARMY",
                                     Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                                     op->GetOpDef().OpName.c_str());
                    }
                    if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                        Unit::Commands::Manager::Edit().Start(unit, request);
                }
            }
            unit->SetProcessedTurn(true);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.parts/NavalEscortEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"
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
