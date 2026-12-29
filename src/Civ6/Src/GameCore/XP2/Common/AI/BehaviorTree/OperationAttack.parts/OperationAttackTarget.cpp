#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DisperseClan.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RangeAttack.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "au/GameCore/AI/BehaviorTree/OperationAttackTarget.cpp.h"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f2060
GameCore::AI::BehaviorTree::ACTION_STATE OperationAttackTarget::Update(
    GameCore::AI::BehaviorTree::NodeData &,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() <= 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26f2100
const char * OperationAttackTarget::Log(
    const GameCore::AI::BehaviorTree::NodeData &,
    GameCore::AI::BehaviorTree::ACTION_STATE,
    const GameCore::AI::BehaviorTree::BehaviorTree &,
    ::String::Basic & output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f2110
void OperationAttackTarget::Execute(
    GameCore::AI::BehaviorTree::NodeData &,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree,
    GameCore::AI::BehaviorTree::Manager &,
    GameCore::Player::Instance & player) {
    GameCore::AI::Operation::OPERATION_POINTS movePoint =
        GameCore::AI::Operation::OP_TARGET_POSITION;
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (player.IsHuman()) return;

    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        const GameCore::PlotCoord & target =
            team.GetOpPosition(movePoint);
        if (!target.IsValid()) return;

        for (unsigned int unitId : team) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            int unitRange = std::max(1, unit->GetRange());
            if (map->GetPlotDistance(unit->GetLocation(), target) > unitRange) {
                GameCore::PlotCoord unitGoal;
                if (unit->GetAiPlanner() &&
                    unit->GetAiPlanner()->CanReach(target, 2, false, unitRange, &unitGoal)) {
                    GameCore::PlotCoord startPos = unit->GetLocation();
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit,
                        GameCore::Unit::Operations::MoveTo::MakeRequest(
                            unitGoal.x, unitGoal.y, 0x10),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message(
                            "%d, %d, %s, Attack Target Move, %s, At %d:%d, Move %d:%d, Arrive %d:%d",
                            gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                            unit->GetDefinition()->GetUnitType(),
                            startPos.x, startPos.y, unitGoal.x, unitGoal.y,
                            unit->GetLocation().x, unit->GetLocation().y);
                    }
                } else {
                    GameCore::PlotCoord startPos = unit->GetLocation();
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit,
                        GameCore::Unit::Operations::MoveTo::MakeRequest(
                            target.x, target.y, 0x10),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message(
                            "%d, %d, %s, Attack Target Move Direct, %s, At %d:%d, Move %d:%d, Arrive %d:%d",
                            gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                            unit->GetDefinition()->GetUnitType(),
                            startPos.x, startPos.y, unitGoal.x, unitGoal.y,
                            unit->GetLocation().x, unit->GetLocation().y);
                    }
                }
            } else if (map->GetPlotDistance(unit->GetLocation(), target) == 0) {
                GameCore::Unit::Commands::Request request =
                    GameCore::Unit::Commands::DisperseClan::MakeRequest();
                if (GameCore::Unit::Commands::Manager::Edit().CanStart(
                        unit, request, false, nullptr)) {
                    GameCore::Unit::Commands::Manager::Edit().Start(unit, request);
                }
            }
            unit->SetProcessedTurn(true);
        }
        for (unsigned int unitId : team) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            const GameCore::AI::Planning::Instance * const & aiPlanner =
                unit->GetAiPlanner();
            if (aiPlanner) {
                GameCore::PlotCoord bestPosition;
                int bestTurnsToAttack = 0;
                for (const GameCore::AI::Planning::Instance::TargetInformation & targetInfo :
                        aiPlanner->GetPotentialTargets()) {
                    if (!(targetInfo.TargetLocation == target)) continue;

                    for (int i = 0; i < targetInfo.NumAttackPositions; ++i) {
                        if (bestPosition.IsValid() &&
                            targetInfo.AttackTurn[i] >= bestTurnsToAttack) continue;
                        bestTurnsToAttack = targetInfo.AttackTurn[i];
                        bestPosition = targetInfo.AttackPositions[i];
                        if (bestPosition == unit->GetLocation()) {
                            bestTurnsToAttack = 0;
                            break;
                        }
                    }
                }

                if (bestPosition.IsValid() && bestTurnsToAttack) {
                    unit->SetProcessedTurn(true);
                    GameCore::PlotCoord startPos = unit->GetLocation();
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit,
                        GameCore::Unit::Operations::MoveTo::MakeRequest(
                            bestPosition.x, bestPosition.y, 0),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message(
                            "%d, %d, %s, Attack Target Move Melee, %s, At %d:%d, Move %d:%d, Arrive %d:%d",
                            gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                            unit->GetDefinition()->GetUnitType(),
                            startPos.x, startPos.y, bestPosition.x, bestPosition.y,
                            unit->GetLocation().x, unit->GetLocation().y);
                    }
                }
            } else {
                int distToTarget =
                    map->GetPlotDistance(unit->GetLocation(), target);
                if (!((unit->GetRange() == 0 && distToTarget >= 2) ||
                      (unit->GetRange() > 0 && distToTarget > unit->GetRange()))) continue;

                unit->SetProcessedTurn(true);
                GameCore::PlotCoord startPos = unit->GetLocation();
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit,
                    GameCore::Unit::Operations::MoveTo::MakeRequest(
                        target.x, target.y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
                if (log) {
                    log->Message(
                        "%d, %d, %s, Attack Target Move Melee, %s, At %d:%d, Move %d:%d, Arrive %d:%d",
                        gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                        unit->GetDefinition()->GetUnitType(),
                        startPos.x, startPos.y, target.x, target.y,
                        unit->GetLocation().x, unit->GetLocation().y);
                }
            }
        }
    }

    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        const GameCore::PlotCoord & target =
            team.GetOpPosition(movePoint);
        bool isTargetGuarded =
            GameCore::Context::Globals::GetMap()->GetPlot(target)->GetUnitCount() > 0;
        if (!isTargetGuarded) continue;

        for (unsigned int unitId : team) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!unit->CanMove()) continue;
            if (unit->GetRange() <= 0) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            GameCore::Unit::Operations::Request request;
            GameCore::Unit::Operations::RangeAttack::MakeRequest(target, &request);
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, request, GameCore::Unit::Operations::USE_REQUEST);
            unit->FinishMoves();
            unit->SetProcessedTurn(true);
            if (log) {
                log->Message(
                    "%d, %d, %s, Attack Target Range Attack, %s, At %d:%d",
                    gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                    unit->GetDefinition()->GetUnitType(),
                    unit->GetLocation().x, unit->GetLocation().y);
            }
        }
    }

    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        const GameCore::PlotCoord & target =
            team.GetOpPosition(movePoint);
        for (unsigned int unitId : team) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!unit->CanMove()) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            unit->SetProcessedTurn(true);
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit,
                GameCore::Unit::Operations::MoveTo::MakeRequest(
                    target.x, target.y, 0x10),
                GameCore::Unit::Operations::USE_REQUEST);
            if (log) {
                log->Message(
                    "%d, %d, %s, Attack Target Melee Attack, %s, At %d:%d",
                    gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                    unit->GetDefinition()->GetUnitType(),
                    unit->GetLocation().x, unit->GetLocation().y);
            }
            unit->FinishMoves();
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
