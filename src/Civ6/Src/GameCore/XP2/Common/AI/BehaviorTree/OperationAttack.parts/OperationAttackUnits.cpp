#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameCore/AI/BehaviorTree/OperationAttackUnits.cpp.h"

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
    const auto teamPoint = GameCore::AI::Operation::OP_BATTLE_POSITION;
    const auto movePoint = GameCore::AI::Operation::OP_TARGET_POSITION;
    bool allowUnequalAttacks = myData.AllowUnequalAttacks.Get()
        ? *myData.AllowUnequalAttacks.Get() : false;

    const auto * op = currentTree.GetOperation();
    const auto * map = GameCore::Context::Globals::GetMap();
    const GameCore::PlayerTypes enemyPlayer = op->GetEnemyPlayer();
    if (player.IsHuman()) return;

    const GameCore::PlotCoord targetPoint = op->GetTargetPoint();
    bool targetIsFriendlyCity = false;
    if (targetPoint.IsValid() && map->GetPlot(targetPoint)) {
        const auto cityAttr = map->GetPlot(targetPoint)->GetCityAttributes();
        targetIsFriendlyCity = cityAttr.IsCity() && cityAttr.GetPlayer() == player.GetID();
    }

    auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    for (const auto & team : *op) {
        if (!team.HasEnemiesInArea() && team.GetNewUnits().size() == 0) continue;

        const HEXVec_i moveTo(
            GameCore::Map::Hexspace::PlotXToX(team.GetOpPosition(movePoint)),
            team.GetOpPosition(movePoint).y);
        const HEXVec_i current(
            GameCore::Map::Hexspace::PlotXToX(team.GetOpPosition(teamPoint)),
            team.GetOpPosition(teamPoint).y);
        const HEXVec_i direction = moveTo - current;
        const GameCore::PlotCoord targetPosition =
            team.GetOpPosition(movePoint);

        ::Types::Vector<const GameCore::Unit::Instance *,
            ::Types::LinearAlloc::Default<1, 0>> teamUnits;
        teamUnits.reserve(team.size());
        for (const auto & unitId : team) {
            auto * unit = player.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath() && unit->CanMove() &&
                unit->GetFormation()->GetUnitCount() == 1 &&
                (!unit->GetBombardCombat() || targetIsFriendlyCity ||
                 unit->GetAIType() == GameCore::UnitAITypes(4))) {
                teamUnits.push_back(unit);
            }
        }

        const GameCore::PlayerTypes owner = player.GetID();
        const GameCore::Player::Diplomacy & playerDiplo = player.GetDiplomacy();
        // Linux XP2 RVA 0x26f4810
        auto takeAllFunc = [](const GameCore::AI::AiTarget & target) {
            return target.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
                   target.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT;
        };
        // Linux XP2 RVA 0x26f4830
        auto closeUnitsFunc = [&teamUnits, &map, &playerDiplo, owner, enemyPlayer](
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
                if (distance <= (unit->GetMovesRemaining().AsInt() < 2
                        ? 2 : unit->GetMovesRemaining().AsInt())) return true;
            }
            return false;
        };
        // Linux XP2 RVA 0x26f4960
        auto alongMarchFunc = [&direction, &current, owner](
            const GameCore::AI::AiTarget & target) {
            if (target.TargetId.GetOwner() == owner) return false;
            const HEXVec_i & marchDirection = direction;
            const HEXVec_i delta =
                HEXVec_i(GameCore::Map::Hexspace::PlotXToX(target.Location), target.Location.y) - current;
            return marchDirection.i * delta.i + marchDirection.j * delta.j +
                   marchDirection.k * delta.k > 0;
        };
        auto eitherFunc = [](const GameCore::AI::AiTarget &) { return true; };

        int targetNearRange = 3;
        // Linux XP2 RVA 0x26f49f0
        auto nearTargetPos = [owner, targetNearRange, targetPosition, &playerDiplo, &map](
            const GameCore::AI::AiTarget & target) {
            if (target.TargetId.GetOwner() != owner &&
                playerDiplo.IsAtWarWith(target.TargetId.GetOwner()) &&
                map->GetPlotDistance(target.Location, targetPosition) <= targetNearRange + target.TargetRange)
                return true;
            return false;
        };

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
        if (targets.size() > 0 && log && log->IsEnabled()) {
            for (uint i = 0; i < targets.size(); ++i) {
                const auto * const targetUnit = GameCore::Unit::CManager::GetUnit(targets[i].TargetId);
                if (targetUnit) {
                    log->Message(
                        "%d, %d, %s, Op Attack Units Targets, Target %d, Owner %d, %s, %d:%d",
                        gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), i,
                        targetUnit->GetOwner(), targetUnit->GetDefinition()->GetUnitType(),
                        targetUnit->GetLocation().x, targetUnit->GetLocation().y);
                } else {
                    log->Message(
                        "%d, %d, %s, Op Attack Units Targets, Target %d, NULL TARGET",
                        gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), i);
                }
            }
        }

        GameCore::AI::CombatOrderVector orders;
        player.GetTacticalAI().PlanCombatMoves(
            teamUnits, targets, orders,
            !allowUnequalAttacks && teamUnits.size() == 1, true);

        for (const auto & order : orders) {
            if (order.MoveIndex >= 0 && log) {
                auto * const unit = player.GetUnits().Find(order.SourceUnit.GetID());
                if (unit) {
                    log->Message(
                        "%d, %d, %s, Operation Attack Units, %s, At %d:%d, Move %d:%d, Attack %d:%d",
                        gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                        unit->GetDefinition()->GetUnitType(),
                        unit->GetLocation().x, unit->GetLocation().y,
                        order.MovePosition.x, order.MovePosition.y,
                        order.AttackPosition.x, order.AttackPosition.y);
                }
            }
        }
        player.GetTacticalAI().ExecuteAttack(orders);
    }
}

} // namespace GameCore::AI::BehaviorTree
