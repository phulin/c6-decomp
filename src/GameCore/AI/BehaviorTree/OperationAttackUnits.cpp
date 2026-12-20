#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackUnits.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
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
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "Hex/GridPolicy_Base.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f11b0
GameCore::AI::BehaviorTree::ACTION_STATE OperationAttackUnits::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    using enum ACTION_STATE;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return BT_FAILURE;
    const auto& config = owner.game->GetConfiguration(owner.id);
    if (!Simulation::operationNpc(config)) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;

    auto& state = data.get<OperationAttackUnitsData>();
    state.EnemiesNear = false;
    for (const auto& team : *operation)
        if (team.HasEnemiesInArea()) state.EnemiesNear = true;
    IdList units;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), units);
    const auto* running = state.AlwaysRunning.Get();
    if (state.EnemiesNear && units.empty()) return BT_FAILURE;
    return running && *running ? BT_RUNNING : BT_SUCCESS;
}

// XP2 pending 0x26f12f0
const char * OperationAttackUnits::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f12f0: mov    rdi,rcx
    0x26f12f3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f12f0);
}

// Linux XP2 RVA 0x26f1300
void OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    auto& state = data.get<OperationAttackUnitsData>();
    const auto* allow = state.AllowUnequalAttacks.Get();
    const bool allowUnequal = allow && *allow;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return;
    const int enemy = int(operation->GetEnemyPlayer());
    const auto& config = player.game->GetConfiguration(player.id);
    if (config.IsHuman() || !Simulation::operationNpc(config)) return;

    const auto& map = *player.game->map;
    const auto& targets = player.GetTargets();
    const auto point = operation->GetTargetPoint();
    bool defending = false;
    if (const auto* tile = point.IsValid() ? map.GetPlot(point) : nullptr) {
        if (!targets.sites_) throw std::logic_error("unit attacks require live city plots");
        const auto& yields = targets.sites_->terrain.builder.yields;
        const auto& plot = yields.plots.at(yields.map.GetPlotIndex(tile->location));
        defending = plot.IsCity(yields.defs) && plot.GetOwner() == player.id;
    }
    const auto hex = [](PlotCoord p) { return HEXVec_i(Simulation::Hexspace::PlotXToX(p), p.y); };
    const auto atWar = [&](int other) {
        if (!targets.strength_) throw std::logic_error("unit attacks require live diplomacy");
        const auto& placement = targets.strength_->placement;
        return placement.players.contains(other) && placement.IsAtWarWith(player.id, other);
    };
    for (const auto& team : *operation) {
        if (!team.HasEnemiesInArea() && team.GetNewUnits().empty()) continue;
        const auto target = team.GetOpPosition(Operation::OPERATION_POINTS{1});
        const auto end = hex(target);
        const auto start = hex(team.GetOpPosition(Operation::OPERATION_POINTS{4}));
        Tactical::UnitList units;
        units.reserve(team.size());
        const auto* roster = player.GetUnits();
        for (auto id : team) {
            const auto* unit = roster->units.Slots().Find(id);
            if (!unit || unit->operations.IsDelayedDeath()) continue;
            const auto& moving = roster->movement.units.at(unit->GetID());
            if (!moving.CanMove()) continue;
            const auto* formation = roster->movement.GetFormation(unit->GetID());
            if (!formation) throw std::logic_error("unit attacks require live formations");
            if (Simulation::FormationCommands::GetUnitCount(*formation) != 1) continue;
            if (!moving.bombard_combat || defending || unit->ai_type == 4) units.push_back(unit);
        }

        // 0x26f4810 first limits the list to the inclusive unit type interval.
        const auto& all = targets.GetTargetList();
        TargetList selected;
        const auto civilian = all.size() ? targets.resolve("TARGET_CIVILIAN_UNIT") : AiTargetType{-1};
        const auto high = all.size() ? targets.resolve("TARGET_HIGH_PRIORITY_UNIT") : AiTargetType{-1};
        selected = all.Filter([&](const AiTarget& t) {
            return t.TargetType >= civilian && t.TargetType <= high;
        });

        if (const auto* nearby = state.NearbyUnits.Get(); !nearby || *nearby) {
            selected = selected.Filter([&](const AiTarget& t) {
                const int other = int(t.TargetId.GetOwner());
                if (other == player.id || (!atWar(other) && enemy == -1)) return false;
                if (enemy != -1 && other != enemy && t.TargetType != civilian) return false;
                for (const auto* unit : units) {
                    const int distance = map.GetPlotDistance(t.Location, unit->GetLocation());
                    const int moves = roster->movement.units.at(unit->GetID()).GetMovesRemaining();
                    if (distance <= std::max(2, FixedPointT<8>::AsInt(moves))) return true;
                }
                return false;
            });
        } else if (const auto* march = state.LineOfMarch.Get(); !march || *march) {
            selected = selected.Filter([&](const AiTarget& t) {
                if (int(t.TargetId.GetOwner()) == player.id) return false;
                const auto p = hex(t.Location);
                const auto product = [](unsigned a, unsigned b, unsigned origin) {
                    return (a - origin) * (b - origin);
                };
                // SETG at 0x26f49da uses the overflow flag of the final ADD.
                const int ij = int(product(p.i, end.i, start.i) + product(p.j, end.j, start.j));
                return std::int64_t(ij) + int(product(p.k, end.k, start.k)) > 0;
            });
        } else if (const auto* near = state.NearTarget.Get(); near && *near) {
            selected = selected.Filter([&](const AiTarget& t) {
                const int other = int(t.TargetId.GetOwner());
                return other != player.id && atWar(other) &&
                       map.GetPlotDistance(t.Location, target) <= int(3u + unsigned(t.TargetRange));
            });
        } else {
            selected = selected.Filter([](const AiTarget&) { return true; });
        }
        CombatOrderVector orders;
        player.GetTacticalAI().PlanCombatMoves(units, selected, orders, !allowUnequal && units.size() == 1, true);
        player.GetTacticalAI().ExecuteAttack(orders);
    }
}

} // namespace GameCore::AI::BehaviorTree
