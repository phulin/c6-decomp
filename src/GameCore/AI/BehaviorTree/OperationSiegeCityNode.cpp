#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/AI/BehaviorTree/OperationSiegeCityNode.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "Simulation/OperationActors.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::AI::BehaviorTree {
namespace {
using SiegeUnits = ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>>;

struct CoverageRecord {
    PlotCoord location;
    DomainTypes domain{};
    bool next{}, previous{};
    int count{};
    Unit::Instance* assigned{};
};
static_assert(sizeof(CoverageRecord) == 0x20);

void positionSiegeUnits(Player::Instance& player, const PlotCoord& center, const IdList& ids,
                        const Rules::Players::Shared::Instance& rules) {
    using GENERALIZEDASSIGNMENT_ALGORITHM::IntVector;
    std::array<CoverageRecord, 6> ring{};
    const auto& map = rules.map();
    // CoverageRecord::Initialize at 0x26f8260 tests the edges between ring plots.
    for (int j = 0; j < 6; ++j) {
        auto& record = ring[j];
        record.location = map.GetAdjacentPlotLocation(center, j);
        if (!record.location.IsValid() || !map.GetPlot(record.location)) {
            record.count = 1;
            continue;
        }
        const auto& plot = rules.plot(record.location);
        record.domain = DomainTypes(plot.water ? 0 : 2);
        const Simulation::Terrain::Edges edges{.river_crossings = plot.river_crossings};
        const auto linked = [&](int neighbor, int crossing) {
            const auto* other = map.GetAdjacentPlot(center, neighbor);
            return other && rules.plot(other->location).water == plot.water && !edges.IsRiverCrossing(crossing);
        };
        record.next = linked((j + 1) % 6, (j + 2) % 6);
        record.previous = linked((j + 5) % 6, (j + 4) % 6);
    }

    SiegeUnits units;
    auto& roster = *player.EditUnits();
    for (auto id : ids) {
        auto* unit = roster.units.Slots().Find(id);
        if (!unit) continue;
        const auto& moving = roster.movement.units.at(unit->GetID());
        if (moving.CanMove() && !moving.bombard_combat && unit->GetAiPlanner()) units.push_back(unit);
    }

    const auto visit = [&](const Unit::Instance& unit, int j, auto apply) {
        apply(ring[j].count);
        if (!rules.ExertsZOC(rules.units().at(unit.GetID()))) return;
        if (ring[j].next) apply(ring[(j + 1) % 6].count);
        if (ring[j].previous) apply(ring[(j + 5) % 6].count);
    };
    const auto reach = [&](const Unit::Instance& unit, int j, unsigned& turns, FixedPointT<8>& left) {
        return rules.units().at(unit.GetID()).GetDomain() == int(ring[j].domain) &&
               unit.GetAiPlanner()->TurnsTo(ring[j].location, turns, left);
    };
    // 0x26f8640 adjusts counts only for same-turn arrivals. A displaced
    // assignment is returned to generalized_assignment by unit index.
    const auto assign = [&](unsigned i, int j, int old, int) {
        auto* unit = units[i];
        const auto change = [&](int direction, int delta) {
            unsigned turns{};
            FixedPointT<8> left{};
            if (reach(*unit, direction, turns, left) && turns == 1)
                visit(*unit, direction, [delta](int& n) { n += delta; });
        };
        if (old >= 0 && ring[old].assigned == unit) {
            ring[old].assigned = nullptr;
            change(old, -1);
        }
        int displaced = -1;
        if (auto* prior = ring[j].assigned) {
            const auto it = std::find(units.begin(), units.end(), prior);
            if (it != units.end()) displaced = int(it - units.begin());
        }
        ring[j].assigned = unit;
        change(j, 1);
        return displaced;
    };
    const auto setup = [&](IntVector& result) {
        for (int j = 0; j < 6; ++j)
            for (unsigned i = 0; i < units.size(); ++i)
                if (units[i]->GetLocation() == ring[j].location) {
                    assign(i, j, -1, 0);
                    result[i] = j;
                }
    };
    // 0x26f8970 temporarily subtracts the old coverage without a turn
    // check. The early zero-profit exit at 0x26f8b0d skips restoration.
    const auto profit = [&](unsigned i, unsigned j, int old) -> unsigned {
        const auto& unit = *units[i];
        unsigned turns{};
        FixedPointT<8> left{};
        if (!ring[j].location.IsValid() || !reach(unit, j, turns, left)) return 0;
        if (old != -1) visit(unit, old, [](int& n) { --n; });
        const bool same = ring[j].assigned == &unit;
        auto gaps = std::count_if(ring.begin(), ring.end(), [](const auto& r) { return !r.count; });
        if (!same && !gaps) return 0;
        bool essential = same && !gaps;
        unsigned score = 0;
        visit(unit, j, [&](int n) {
            score += 1 + (n == int(same));
            if (same) essential &= n == 1;
            else if (!n) --gaps;
        });
        if (old != -1) visit(unit, old, [](int& n) { ++n; });
        const bool closes = !same && turns == 1 && !gaps;
        return score * (1 + (turns == 1) + (left != FixedPointT<8>{})) + (essential || closes ? 100 : 0);
    };
    const auto select = [](IntVector weights, IntVector profits, unsigned capacity) {
        IntVector selected(weights.size(), 0);
        const auto best = std::max_element(profits.begin(), profits.end());
        if (capacity && best != profits.end() && *best > 0) selected[best - profits.begin()] = 1;
        return selected;
    };
    const auto assignments = GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
        units.size(), 6, setup, profit, [](unsigned, unsigned) { return 1u; },
        [](unsigned) { return 1u; }, assign, select, 3);

    const auto& occupants = player.game->grants->occupants;
    bool moved;
    do {
        moved = false;
        for (const auto& record : ring) {
            auto* unit = record.assigned;
            if (!unit) continue;
            const auto layer = unit->GetLocationLayer(occupants);
            const auto blocked = [&](auto key) {
                return std::any_of(ring.begin(), ring.end(), [&](const auto& other) {
                    return other.assigned && Simulation::UnitLifetime::GetComponentID(*other.assigned) == key;
                });
            };
            if (std::ranges::any_of(occupants.GetUnits(record.location, layer), blocked)) continue;
            const auto before = unit->GetLocation();
            player.roster->manager.SetProcessedTurn(unit->GetID(), true);
            auto& orders = player.game->commands->worlds.formation->operations(*unit);
            orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, record.location.x, record.location.y, 0x10));
            moved |= before != unit->GetLocation();
        }
    } while (moved);
}
} // namespace

// Linux XP2 RVA 0x26f75d0
GameCore::AI::BehaviorTree::ACTION_STATE OperationSiegeCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    using enum ACTION_STATE;
    const auto& config = owner.game->GetConfiguration(owner.id);
    if (!Simulation::operationNpc(config)) return BT_FAILURE;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;
    if (operation->GetEnemyPlayer() == PlayerTypes{-1}) return BT_ERROR;
    IdList ids;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ids);
    return ids.empty() ? BT_FAILURE : BT_SUCCESS;
}

// XP2 pending 0x26f7680
const char * OperationSiegeCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f7680: mov    rdi,rcx
    0x26f7683: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f7680);
}

// Linux XP2 RVA 0x26f7690
void OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    using Unit::Operations::RangeAttack;
    const auto& game = *player.game;
    const auto& config = game.GetConfiguration(player.id);
    if (config.IsHuman() || !Simulation::operationNpc(config)) return;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return;
    const auto& target = operation->GetTargetPoint();
    const int enemy = int(operation->GetEnemyPlayer());
    IdList ids;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ids);
    auto& roster = *player.EditUnits();
    const auto find = [&](unsigned id) { return roster.units.Slots().Find(id); };
    const auto first = std::find_if(ids.begin(), ids.end(), [&](auto id) { return find(id) != nullptr; });
    if (first == ids.end()) return;
    const auto* registry = game.operations;
    if (!registry && game.components) registry = Simulation::UnitOperations::Registry::Get(*game.components);
    const auto* attack = registry ? dynamic_cast<const RangeAttack*>(
        registry->GetHandlerFromHash(RangeAttack::GetOperationHash())) : nullptr;
    if (!attack || !game.commands || !game.commands->worlds.formation)
        throw std::logic_error("siege needs live combat and formation orders");
    auto& formations = *game.commands->worlds.formation;
    auto& lifetime = formations.lifetime;
    const auto& combat = attack->world;
    const auto& rules = combat.placement(combat.actor(roster.movement.units.at(find(*first)->GetID())));
    const auto* plot = rules.map().GetPlot(target);
    if (!plot) return;
    bool prevented = false;
    if (enemy != -1) {
        const bool free = game.IsFreeCities(enemy);
        if (!free) {
            const auto walls = combat.wall_effects.find(enemy);
            if (walls != combat.wall_effects.end() && walls->second.buildings)
                prevented = walls->second.buildings->GetCityUrbanDefenses() > 0;
        }
        const auto& site = rules.plot(target).district;
        if (site && site->defensible) {
            // GetDistrictAt precedes movement. The later siege query resolves
            // the plot's district again after all wall approaches have run.
            const auto* defenses = combat.district ? combat.district(*site).walls : nullptr;
            const auto* city = defenses ? &defenses->city : nullptr;
            const auto at = lifetime.districts.find(plot->index);
            if (!city && at != lifetime.districts.end()) {
                const auto key = at->second.city;
                const auto owner = lifetime.world.players.find(key.owner);
                if (owner != lifetime.world.players.end())
                    city = Simulation::TeleportOperations::FindCity(owner->second, key.id);
            }
            if (city && free) {
                const auto* cities = game.components ? FreeCities::Manager::Get(*game.components) : combat.free_cities;
                if (const auto* record = cities ? cities->GetFreeCityAt(city->GetLocation()) : nullptr)
                    prevented = record->GetUrbanDefenses() > 0;
            } else if (city) {
                const Simulation::RangedOperations::CityWalls walls{*city};
                prevented |= walls.GetPreventBypassOuterDefenses();
                prevented |= walls.GetPreventMeleeAttackOuterDefenses();
            }
        }
    }
    for (auto id : ids) {
        auto* unit = find(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const auto& moving = roster.movement.units.at(unit->GetID());
        if (!moving.CanMove()) continue;
        const auto& actor = combat.actor(moving);
        if (prevented || !(actor.IsBypassWalls() || actor.IsEnableWallAttack() ||
                           actor.HasAnyBypassWallsPromotionClass() || actor.HasAnyEnableWallAttackPromotionClass())) continue;
        const auto* planner = unit->GetAiPlanner();
        PlotCoord destination;
        if (!planner || !planner->CanReach(target, 1, false, 1, &destination)) continue;
        player.roster->manager.SetProcessedTurn(unit->GetID(), true);
        auto& orders = formations.operations(*unit);
        orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, destination.x, destination.y, 0));
    }

    const auto at = lifetime.districts.find(plot->index);
    if (at == lifetime.districts.end()) return;
    if (!lifetime.IsBesieged(at->second, target))
        positionSiegeUnits(player, plot->location, ids, rules);
    if (!lifetime.IsBesieged(at->second, target)) return;
    for (auto id : ids) {
        auto* unit = find(id);
        if (!unit || !roster.movement.units.at(unit->GetID()).CanMove() ||
            unit->operations.IsDelayedDeath() || unit->range <= 0) continue;
        Simulation::SkipTurn::Request request;
        RangeAttack::MakeRequest(*registry, target, request);
        auto& orders = formations.operations(*unit);
        if (!orders.CanStart(request)) continue;
        orders.Add(request);
        player.roster->manager.SetProcessedTurn(unit->GetID(), true);
    }
}

} // namespace GameCore::AI::BehaviorTree
