#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackCityNode.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "Simulation/OperationActors.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4ec0
GameCore::AI::BehaviorTree::ACTION_STATE OperationAttackCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    using enum ACTION_STATE;
    const auto& config = owner.game->GetConfiguration(owner.id);
    if (!Simulation::operationNpc(config)) return BT_FAILURE;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;
    const auto* point = owner.game->map->GetPlot(operation->GetTargetPoint());
    const auto* sites = owner.GetTargets().sites_;
    if (!sites || !point) return BT_FAILURE;
    const auto& yields = sites->terrain.builder.yields;
    const auto& plot = yields.plots.at(yields.map.GetPlotIndex(point->location));
    const int type = plot.GetDistrictType();
    if (!plot.IsCity(yields.defs)) {
        if (type == -1) return BT_FAILURE;
        // Optional<bool>::operator! at 0x26f91c0 tests presence, including an explicit false.
        const auto* district = Definitions::GetDistrictDefinitions().At(unsigned(type));
        if (!district || !district->IsZOC().has_value()) return BT_FAILURE;
    }
    IdList units;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), units);
    return units.empty() ? BT_FAILURE : BT_RUNNING;
}

// XP2 pending 0x26f4fe0
const char * OperationAttackCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f4fe0: mov    rdi,rcx
    0x26f4fe3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f4fe0);
}

// Linux XP2 RVA 0x26f4ff0
void OperationAttackCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    const auto* operation = currentTree.GetOperation();
    const auto& config = player.game->GetConfiguration(player.id);
    if (!operation || config.IsHuman() || !Simulation::operationNpc(config)) return;
    const auto& map = *player.game->map;
    for (const auto& team : *operation) {
        Tactical::UnitList units;
        units.reserve(team.size());
        for (auto id : team) {
            const auto* roster = player.GetUnits();
            const auto* unit = roster->units.Slots().Find(id);
            if (unit && !unit->operations.IsDelayedDeath() && roster->movement.units.at(unit->GetID()).CanMove())
                units.push_back(unit);
        }
        const auto center = operation->GetTargetPoint();
        const auto& targets = player.GetTargets();
        const auto& all = targets.GetTargetList();
        const auto district = all.size() ? targets.resolve("TARGET_ENEMY_COMBAT_DISTRICT") : AiTargetType{-1};
        const auto nearby = all.Filter([&](const AiTarget& t) {
            return t.TargetType == district && map.GetPlotDistance(t.Location, center) < 4;
        });
        CombatOrderVector orders;
        player.GetTacticalAI().PlanCombatMoves(units, nearby, orders, false, true);
        player.GetTacticalAI().ExecuteAttack(orders);
        if (operation->begin() == operation->end()) break;
    }
}

} // namespace GameCore::AI::BehaviorTree
