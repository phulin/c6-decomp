#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/OperationAttackUnits.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "HEXVec_i.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"

#include <algorithm>

namespace GameCore::AI {
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f11b0
GameCore::AI::BehaviorTree::ACTION_STATE OperationAttackUnits::Update(
    GameCore::AI::BehaviorTree::NodeData & data,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    const auto * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    auto & myData = data.OperationAttackUnits;
    myData.EnemiesNear = false;
    for (const auto & it : *op) {
        if (it.HasEnemiesInArea()) myData.EnemiesNear = true;
    }

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    GameCore::AI::BehaviorTree::ACTION_STATE successValue = ACTION_STATE::BT_SUCCESS;
    if (myData.AlwaysRunning.Get()) {
        successValue = *myData.AlwaysRunning.Get()
            ? ACTION_STATE::BT_RUNNING : ACTION_STATE::BT_SUCCESS;
    }
    if (myData.EnemiesNear && myUnits.size() == 0) {
        successValue = ACTION_STATE::BT_FAILURE;
    }
    return successValue;
}

// Linux XP2 RVA 0x26f1300
void OperationAttackUnits::Execute(
    GameCore::AI::BehaviorTree::NodeData & data,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree,
    GameCore::AI::BehaviorTree::Manager &,
    GameCore::Player::Instance & player) {
    auto & myData = data.OperationAttackUnits;
    bool allowUnequalAttacks = false;
    if (myData.AllowUnequalAttacks.Get()) {
        allowUnequalAttacks = *myData.AllowUnequalAttacks.Get();
    }

    const auto * op = currentTree.GetOperation();
    const auto * map = GameCore::Context::Globals::GetMap();
    const GameCore::PlayerTypes enemyPlayer = op->GetEnemyPlayer();
    if (player.IsHuman()) return;

    const GameCore::PlotCoord targetPoint = op->GetTargetPoint();
    bool targetIsFriendlyCity;
    if (targetPoint.IsValid()) {
        if (map->GetPlot(targetPoint)) {
            const GameCore::Map::Plot::CityAttributes cityAttr =
                map->GetPlot(targetPoint)->GetCityAttributes();
            if (cityAttr.IsCity()) {
                targetIsFriendlyCity = cityAttr.GetPlayer() == player.GetID();
            } else {
                targetIsFriendlyCity = false;
            }
        } else {
            targetIsFriendlyCity = false;
        }
    } else {
        targetIsFriendlyCity = false;
    }

    auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    for (const auto & team : *op) {
        if (!team.HasEnemiesInArea() && team.GetNewUnits().size() == 0) continue;

        const GameCore::AI::Operation::OPERATION_POINTS movePoint =
            GameCore::AI::Operation::OP_TARGET_POSITION;
        const GameCore::AI::Operation::OPERATION_POINTS teamPoint =
            GameCore::AI::Operation::OP_BATTLE_POSITION;
        const HEXVec_i moveTo(
            GameCore::Map::Hexspace::PlotXToX(team.GetOpPosition(movePoint)),
            team.GetOpPosition(movePoint).y);
        const HEXVec_i current(
            GameCore::Map::Hexspace::PlotXToX(team.GetOpPosition(teamPoint)),
            team.GetOpPosition(teamPoint).y);
        const HEXVec_i direction(
            moveTo.i - current.i, moveTo.j - current.j, moveTo.k - current.k);
        const GameCore::PlotCoord targetPosition =
            team.GetOpPosition(movePoint);

        ::Types::Vector<const GameCore::Unit::Instance *,
            ::Types::LinearAlloc::Default<1, 0>> teamUnits;
        teamUnits.reserve(team.size());
        for (const auto & unitId : team) {
            auto * unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath()) continue;
            if (!unit->CanMove()) continue;
            if (unit->GetFormation()->GetUnitCount() != 1) continue;
            if (!unit->GetBombardCombat() || targetIsFriendlyCity ||
                unit->GetAIType() == GameCore::UnitAITypes(4)) {
                teamUnits.push_back(unit);
            }
        }

        const GameCore::PlayerTypes owner = player.GetID();
        const GameCore::Player::Diplomacy & playerDiplo = player.GetDiplomacy();
        int targetNearRange = 3;
        const auto takeAllFunc = [](const GameCore::AI::AiTarget & target) {
            return target.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
                   target.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT;
        };
        const auto closeUnitsFunc = [&teamUnits, &map, &playerDiplo, owner, enemyPlayer](
            const GameCore::AI::AiTarget & target) {
            if (target.TargetId.GetOwner() == owner) return false;
            if (!playerDiplo.IsAtWarWith(target.TargetId.GetOwner()) &&
                enemyPlayer == GameCore::PlayerTypes(-1)) {
                return false;
            }
            if (enemyPlayer != GameCore::PlayerTypes(-1) &&
                target.TargetId.GetOwner() != enemyPlayer &&
                target.TargetType != GameCore::AI::TARGET_CIVILIAN) {
                return false;
            }
            for (const auto * unit : teamUnits) {
                const int distance = map->GetPlotDistance(target.Location, unit->GetLocation());
                const int maxMoves = unit->GetMovesRemaining().AsInt() >= 2
                    ? unit->GetMovesRemaining().AsInt() : 2;
                if (distance <= maxMoves) return true;
            }
            return false;
        };
        const auto alongMarchFunc = [&direction, &current, enemyPlayer](
            const GameCore::AI::AiTarget & target) {
            if (target.TargetId.GetOwner() == enemyPlayer) return false;
            const HEXVec_i * marchDirection = &direction;
            const HEXVec_i targetHex(
                GameCore::Map::Hexspace::PlotXToX(target.Location), target.Location.y);
            const HEXVec_i delta(
                targetHex.i - current.i, targetHex.j - current.j, targetHex.k - current.k);
            return marchDirection->i * delta.i + marchDirection->j * delta.j +
                   marchDirection->k * delta.k > 0;
        };
        const auto nearTargetPos = [owner, targetNearRange, targetPosition, &playerDiplo, &map](
            const GameCore::AI::AiTarget & target) {
            if (target.TargetId.GetOwner() == owner) return false;
            if (!playerDiplo.IsAtWarWith(target.TargetId.GetOwner())) return false;
            const int distance = map->GetPlotDistance(target.Location, targetPosition);
            const int maxDistance = targetNearRange + target.TargetRange;
            return distance <= maxDistance;
        };
        const auto eitherFunc = [](const GameCore::AI::AiTarget &) { return true; };

        GameCore::AI::TargetList targets;
        targets = player.GetTargets().GetTargetList().Filter(takeAllFunc);
        if (!myData.NearbyUnits.Get() || *myData.NearbyUnits.Get()) {
            targets = targets.Filter(closeUnitsFunc);
        } else if (!myData.LineOfMarch.Get() || *myData.LineOfMarch.Get()) {
            targets = targets.Filter(alongMarchFunc);
        } else if (myData.NearTarget.Get() && *myData.NearTarget.Get()) {
            targets = targets.Filter(nearTargetPos);
        } else {
            targets = targets.Filter(eitherFunc);
        }

        const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        if (targets.size() && log && log->IsEnabled()) {
            for (uint i = 0; i < targets.size(); ++i) {
                const auto & target = targets[i];
                const auto * targetUnit = GameCore::Unit::CManager::GetUnit(target.TargetId);
                if (targetUnit) {
                    log->Message(
                        "%d, %d, %s, Op Attack Units Targets, Target %d, Owner %d, %s, %d:%d",
                        gameTurn, owner, op->GetOpDef().OpName.c_str(), i,
                        targetUnit->GetOwner(), targetUnit->GetDefinition()->GetUnitType(),
                        targetUnit->GetLocation().x, targetUnit->GetLocation().y);
                } else {
                    log->Message(
                        "%d, %d, %s, Op Attack Units Targets, Target %d, NULL TARGET",
                        gameTurn, owner, op->GetOpDef().OpName.c_str(), i);
                }
            }
        }

        GameCore::AI::CombatOrderVector orders;
        player.GetTacticalAI().PlanCombatMoves(
            teamUnits, targets, orders,
            !allowUnequalAttacks && teamUnits.size() == 1, true);

        for (const auto & order : orders) {
            if (log && order.MoveIndex >= 0) {
                const auto * unit = player.GetUnits().Find(order.SourceUnit.GetID());
                if (unit && log->IsEnabled()) {
                    log->Message(
                        "%d, %d, %s, Operation Attack Units, %s, At %d:%d, Move %d:%d, Attack %d:%d",
                        gameTurn, owner, op->GetOpDef().OpName.c_str(),
                        unit->GetDefinition()->GetUnitType(),
                        order.CurrentPosition.x, order.CurrentPosition.y,
                        order.MovePosition.x, order.MovePosition.y,
                        order.AttackPosition.x, order.AttackPosition.y);
                }
            }
        }
        player.GetTacticalAI().ExecuteAttack(orders);
    }
}

} // namespace GameCore::AI::BehaviorTree
