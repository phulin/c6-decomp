#include "Types/Vector.inl"
#include "FixedPointT.inl"

#include "GameCore/AI/BehaviorTree/OperationMakeFormation.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Unit/Commands/FormArmy.hpp"
#include "GameCore/Unit/Commands/FormCorps.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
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
