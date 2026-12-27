#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/BehaviorTree/OperationAttackCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/CombatOrderVector.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/IdList.hpp"
#include "au/GameCore/AI/BehaviorTree/OperationAttackCityNode.cpp.h"

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4ec0
ACTION_STATE OperationAttackCityNode::Update(NodeData &, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    const auto * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    const auto * map = Context::Globals::GetMap();
    const auto * targetPlot = map->GetPlot(op->GetTargetPoint());
    const GameCore::DistrictTypes district = targetPlot->GetCityAttributes().GetDistrictType();
    if (!targetPlot->IsCity()) {
        if (static_cast<int>(district) == -1) return ACTION_STATE::BT_FAILURE;
        const auto * definition = Definitions::GetDistrictDefinitions().At(static_cast<uint>(district));
        if (!definition->IsZOC()) return ACTION_STATE::BT_FAILURE;
    }

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() == 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26f4fe0
const char * OperationAttackCityNode::Log(const NodeData &, ACTION_STATE, const BehaviorTree &, ::String::Basic & output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f4ff0
void OperationAttackCityNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager & manager, GameCore::Player::Instance & player) {
    const GameCore::AI::Operation::OPERATION_POINTS movePoint = GameCore::AI::Operation::OP_TARGET_POSITION;
    const GameCore::AI::Operation::OPERATION_POINTS teamPoint = GameCore::AI::Operation::OP_CURRENT_TEAM_POSITION;
    const auto * op = currentTree.GetOperation();
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    if (player.IsHuman()) return;

    GameCore::Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    using UnitList = ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>>;
    for (const auto & team : *op) {
        UnitList teamUnits;
        teamUnits.reserve(team.size());
        for (const unsigned int & unitId : team) {
            GameCore::Unit::Instance * const & unit = player.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath() && unit->CanMove()) teamUnits.push_back(unit);
        }

        const GameCore::PlotCoord & targetLocation = op->GetTargetPoint();
        const int CITY_RANGE = 3;
        GameCore::AI::TargetList targetList = player.GetTargets().GetTargetList().Filter([map, targetLocation, CITY_RANGE](const GameCore::AI::AiTarget & target) {
            return target.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT
                && map->GetPlotDistance(target.Location, targetLocation) <= CITY_RANGE;
        });

        GameCore::AI::CombatOrderVector orders;
        player.GetTacticalAI().PlanCombatMoves(teamUnits, targetList, orders, false, true);

        const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        for (const GameCore::AI::CombatOrders & order : orders) {
            if (order.MoveIndex >= 0 && log) {
                GameCore::Unit::Instance * const unit = player.GetUnits().Find(order.SourceUnit.GetID());
                log->Message("%d, %d, %s, Operation City Attack, %s, %d:%d, Move %d:%d, Attack %d:%d",
                    gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                    unit->GetLocation().x, unit->GetLocation().y,
                    order.MovePosition.x, order.MovePosition.y,
                    order.AttackPosition.x, order.AttackPosition.y);
            }
        }

        player.GetTacticalAI().ExecuteAttack(orders);
        if (op->begin() == op->end()) {
            log->Message("%d, %d, %s, Exiting OperationAttackCityNode::Execute() early because operation was completed",
                gameTurn, player.GetID(), op->GetOpDef().OpName.c_str());
            break;
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
