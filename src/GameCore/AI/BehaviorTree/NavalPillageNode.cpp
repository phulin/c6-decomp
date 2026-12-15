#include "GameCore/AI/BehaviorTree/NavalPillageNode.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "RecycledIDContainer.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Tactical.hpp"

namespace GameCore::AI::BehaviorTree {

// XP2 pending 0x26e9890
const char * NavalPillageNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e9890: mov    rdi,rcx
    0x26e9893: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e9890);
}

// Linux XP2 RVA 0x26e9810
ACTION_STATE NavalPillageNode::Update(NodeData&, const Player::Instance& owner, BehaviorTree& tree) {
    IdList units;
    owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), units);
    return units.empty() ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26e98a0
void NavalPillageNode::Execute(NodeData&, BehaviorTree& tree, Manager&, Player::Instance& player) {
    const auto& config = player.game->GetConfiguration(player.id);
    if (config.IsHuman() || config.IsMajor()) return;
    IdList ids;
    player.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);
    Tactical::UnitList units;
    const auto* roster = player.GetUnits();
    const auto eligible = [&](const Unit::Instance* unit) {
        return unit && !unit->operations.IsDelayedDeath() && roster->movement.units.at(unit->GetID()).CanMove();
    };
    for (auto id : ids) {
        const auto* unit = RecycledIDContainer<const Unit::Instance>::Find(roster->units, id);
        if (eligible(unit)) units.push_back(unit);
    }

    CombatOrderVector orders;
    for (const auto* unit : units) {
        if (!eligible(unit)) continue;
        const auto* planner = unit->GetAiPlanner();
        if (!planner) continue;
        const auto& potential = planner->GetPotentialTargets();
        if (potential.empty()) continue;
        const auto& targets = player.GetTargets();
        const auto district = targets.resolve("TARGET_ENEMY_COMBAT_DISTRICT");
        auto chosen = std::find_if(potential.begin(), potential.end(), [&](const auto& t) {
            return t.TargetType == district && t.NumAttackPositions > 0;
        });
        if (chosen == potential.end()) {
            if (unit->range <= 0) continue;
            const auto low = targets.resolve("TARGET_LOW_PRIORITY_UNIT");
            const auto high = targets.resolve("TARGET_HIGH_PRIORITY_UNIT");
            chosen = std::find_if(potential.begin(), potential.end(), [&](const auto& t) {
                return t.TargetType >= low && t.TargetType <= high;
            });
            if (chosen == potential.end()) continue;
        }
        // Both branches match the full component ID, then plan for the original group.
        // Predicates 0x26e9e70 and 0x26e9e80
        auto selected = targets.GetTargetList().Filter([id = chosen->TargetId](const AiTarget& target) {
            return target.TargetId == id;
        });
        player.GetTacticalAI().PlanCombatMoves(units, selected, orders, false, true);
        player.GetTacticalAI().ExecuteAttack(orders);
    }
}

} // namespace GameCore::AI::BehaviorTree
