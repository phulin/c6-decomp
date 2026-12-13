#include "c6/builder_operations.hpp"
#include "c6/player_events.hpp"
#include "c6/fortify.hpp"
#include "c6/great_people.hpp"
#include "c6/pillage.hpp"
#include "c6/terrain.hpp"
#include "c6/trade.hpp"
#include "c6/unit_activation.hpp"
#include "c6/unit_pillage.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::builder {
namespace {
namespace ops = skip_turn;
using unit_operations::Registry;

bool valid(const auto& rows, Id index) {
    return static_cast<Hash>(index) < rows.size();
}

StartingUnit& actor(World& world, const ops::Manager& manager) {
    auto& player = world.game.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("builder operation requires the live unit and queue");
    return unit;
}

void finish_moves(World& world, const StartingUnit& unit) {
    auto& grants = world.game.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

void exhaust(World& world, ops::Manager& manager, StartingUnit& unit) {
    manager.Send({static_cast<ops::EventType>(0xc1300ee7), 0, 0});
    world.game.DelayedDestroy(&unit);
}

Id forest(const World& world) {
    const auto& rows = world.yields.defs.features;
    const auto it = std::ranges::find(rows, initialization::MakeHash("FEATURE_FOREST"),
                                      &plot_yield::Feature::hash);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

PlayerResources& account(World& world, Id player) {
    auto* stock = world.players.at(player).stock;
    if (!stock) throw std::logic_error("route cost requires the builder's resource account");
    return *stock;
}

} // namespace

// Linux XP2 RVA 0x2a3e290
bool Improvement::IsRemovable() const { return removable; }

// Linux XP2 RVA 0x2a3e000
bool Improvement::IsBuildOnAdjacentPlot() const { return adjacent_plot; }

// Linux XP2 RVA 0x2dc5190
bool Improvement::IsAllowImpassableMovement() const { return allow_impassable_movement; }

// Linux XP2 RVA 0x2a78350
bool Planting::HasFeaturesModifiedUnlock(Id player, Id feature) const {
    const auto it = unlocks.find(player);
    if (it == unlocks.end()) return false;
    const auto& grants = terrain.world.build.game.grants;
    for (auto [type, civic] : it->second) {
        if (type == feature && grants.players.at(player).culture.HasCivic(grants.civics, civic))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d189f0
bool Planting::CanPlayerAddFeature(Id type, const Plot* p, Id player, bool, Id* missing) const {
    if (!p || !terrain.CanHaveFeature(*p, type)) return false;
    const auto& world = terrain.world.build;
    const auto& plot = world.yields.plots.at(p->index);
    if (plot.feature != -1 || plot.improvement != -1 || !valid(world.yields.defs.features, type))
        return false;
    const auto civic = add_civic.find(type);
    if (civic == add_civic.end() || civic->second == -1) return true;
    const auto& grants = world.game.grants;
    if (grants.players.at(player).culture.HasCivic(grants.civics, civic->second) ||
        HasFeaturesModifiedUnlock(player, type)) return true;
    if (missing) *missing = civic->second;
    return false;
}

// Linux XP2 RVA 0x2d18950
bool Planting::CanUnitAddFeature(Id type, const Plot* p, const StartingUnit* unit, bool,
                                 Id* missing) const {
    const auto& world = terrain.world.build;
    if (!p || !unit || unit->owner != world.yields.plots.at(p->index).owner ||
        world.tiles.at(p->index).flooded) return false;
    return CanPlayerAddFeature(type, p, unit->owner, false, missing);
}

// Linux XP2 RVA 0x2da6680
void Planting::SetFeatureHasBeenAdded(const Plot& p, bool value) {
    terrain.world.feature_plots[p.index].added = value;
}

// Linux XP2 RVA 0x2da62c0
PlantForest::PlantForest(Planting& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2da6250
std::unique_ptr<PlantForest> PlantForest::Create(Planting& rules) {
    return std::make_unique<PlantForest>(rules);
}

// Linux XP2 RVA 0x2da6220
bool PlantForest::Register(Registry& registry, Planting& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da6670
Hash PlantForest::GetOperationHash() { return 0x2c5b585e; }

// Linux XP2 RVA 0x2da6290
Id PlantForest::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da6650
ops::Request PlantForest::MakeRequest(const ops::Context& context) {
    return ops::Request{ops::Operation{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da62f0
bool PlantForest::CanStart(const ops::Manager& manager, const ops::Operation&,
                           std::optional<PlotCoord> location, bool visible_only) const {
    auto& world = rules.terrain.world.build;
    const auto& unit = actor(world, manager);
    if (GetBuildCharges(unit) <= 0 || unit.IsGreatPerson() || !manager.unit.CanMove()) return false;
    const auto* p = location ? world.yields.map.GetPlot(*location) : nullptr;
    if (!p) return false;
    const auto& plot = world.yields.plots.at(p->index);
    if (plot.GetDistrictType() != -1 ||
        (unit.owner != -1 && world.yields.GetVisibleResource(unit.owner, plot.resource) != -1) ||
        plot.improvement != -1 || plot.feature != -1 ||
        harvest::GetFormationClass(world.game.grants, unit) != 2) return false;
    const Id type = forest(world);
    return type != -1 && rules.CanUnitAddFeature(type, p, &unit, visible_only);
}

// Linux XP2 RVA 0x2da6420
void PlantForest::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& harvest = rules.terrain.world;
    auto& world = harvest.build;
    auto& unit = actor(world, manager);
    world.ReportObserver(manager, unit);
    const auto* local = world.GetLocalPlayerVisibility();
    const bool visible = local && local->IsVisible(unit.operations.location);
    manager.Send({ops::EventType::started, hash, 0});
    if (visible) manager.Send({ops::EventType(0x981a9186), 0xeebd0d4c});
    const auto* p = world.yields.map.GetPlot(unit.operations.location);
    if (!p) throw std::invalid_argument("Plant Forest requires a placed unit");
    rules.SetFeatureHasBeenAdded(*p, true);
    if (harvest.terrain_report) harvest.terrain_report(0x878cd252, unit.operations.location, 0);
    const Id type = forest(world);
    if (type == -1) throw std::logic_error("missing FEATURE_FOREST");
    const auto* current = world.yields.map.GetPlot(unit.operations.location);
    if (!current) throw std::invalid_argument("Plant Forest requires a placed unit");
    rules.terrain.SetFeatureType(*current, type, -1);
    ChangeBuildCharges(unit, -1, manager.effects);
    if (GetBuildCharges(unit) > 0) finish_moves(world, unit);
    else exhaust(world, manager, unit);
    data.action = true;
}

// Linux XP2 RVA 0x2dc79b0
RemoveImprovement::RemoveImprovement(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2dc7910
std::unique_ptr<RemoveImprovement> RemoveImprovement::Create(World& world) {
    return std::make_unique<RemoveImprovement>(world);
}

// Linux XP2 RVA 0x2dc78e0
bool RemoveImprovement::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc7b30
Hash RemoveImprovement::GetOperationHash() { return 0xb1a33524; }

// Linux XP2 RVA 0x2dc7980
Id RemoveImprovement::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Inherited request uses the same operation hash.
// Linux XP2 RVA 0x2daa070
ops::Request RemoveImprovement::MakeRequest(const ops::Context& context) {
    return ops::Request{ops::Operation{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2dc79e0
bool RemoveImprovement::CanStart(const ops::Manager& manager, const ops::Operation&,
                                 std::optional<PlotCoord> location, bool) const {
    const auto* p = location ? world.yields.map.GetPlot(*location) : nullptr;
    if (!p) return false;
    const auto& unit = actor(world, manager);
    if (GetBuildCharges(unit) <= 0 || unit.IsGreatPerson() || !manager.unit.CanMove()) return false;
    const auto& plot = world.yields.plots.at(p->index);
    const auto& tile = world.tiles.at(p->index);
    if (plot.improvement == -1 || !world.definitions.at(plot.improvement).IsRemovable() ||
        world.HasFallout(p->index) || tile.flooded) return false;
    if (plot.owner == unit.owner || world.game.plots.at(p->index).improvement_owner == unit.owner)
        return true;
    const auto* other = world.yields.players.GetValidPlayer(plot.owner);
    return plot.owner != -1 && other && other->suzerain == unit.owner;
}

// Linux XP2 RVA 0x2da9f50
void RemoveImprovement::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = actor(world, manager);
    world.ReportObserver(manager, unit);
    const auto* p = world.yields.map.GetPlot(unit.operations.location);
    if (!p) throw std::invalid_argument("Remove Improvement requires a placed unit");
    const Id old = world.yields.plots.at(p->index).improvement;
    if (old != -1) {
        manager.Send({ops::EventType::started, hash, old});
        world.SetImprovementType(world.yields.map.GetPlot(unit.operations.location), -1, unit.owner, -1, false);
        finish_moves(world, unit);
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x242d630
Id Route::GetPlacementValue() const { return placement; }

// Linux XP2 RVA 0x2bcea40
bool Route::IsPlacementRequiresRoutePresent() const { return requires_route; }

// Linux XP2 RVA 0x2bcea50
bool Route::IsPlacementRequiresOwnedTile() const { return owned; }

// Linux XP2 RVA 0x2bceae0
bool Route::IsBuildOnlyWithUnit() const { return unit_only; }

// Linux XP2 RVA 0x2bce960
bool Route::IsSupportsBridges() const { return bridges; }

// Linux XP2 RVA 0x2dc5d40
Id Route::GetBuildWithUnitChargeCost() const { return charges; }

// Linux XP2 RVA 0x2dc5d90
Id RouteCost::GetBuildWithUnitCost() const { return cost; }

// Linux XP2 RVA 0x2955df0
Id Routes::GetTypeIndex(Hash value) const {
    if (value < definitions.size()) return Id(value);
    if (!IsHash(value)) return -1;
    const auto it = std::ranges::find(definitions, value, &Route::hash);
    return it == definitions.end() ? -1 : Id(it - definitions.begin());
}

// Linux XP2 RVA 0x2951eb0
Id Routes::GetIndex(Hash value) const { return GetTypeIndex(value); }

// Linux XP2 RVA 0x2b95f00
Id Routes::GetImprovedRouteLevel(Id owner) const {
    const auto it = improved_level.find(owner);
    return it == improved_level.end() ? 0 : it->second;
}

// Linux XP2 RVA 0x2bcdb40
bool Routes::CanHaveRoute(PlotCoord location, Id type) const {
    return CanHaveRoute(map.build.yields.map.GetPlot(location), type);
}

// Linux XP2 RVA 0x2bcdb70
bool Routes::CanHaveRoute(const Plot* p, Id type) const {
    if (!p) return false;
    if (type == -1) return true;
    const auto& yields = map.build.yields;
    if (yields.plots.at(p->index).IsWater(yields.defs) || !valid(definitions, type)) return false;
    const auto& row = definitions[type];
    const auto& route = map.routes.at(p->index);
    if (row.IsPlacementRequiresRoutePresent() && !route.IsRoute()) return false;
    const Id old = route.GetRouteType();
    return !valid(definitions, old) || definitions[old].GetPlacementValue() <= row.GetPlacementValue();
}

// Linux XP2 RVA 0x2bcdc10
Id Routes::GetBestRouteToBuild(PlotCoord location, Id owner, Id unit) const {
    return GetBestRouteToBuild(map.build.yields.map.GetPlot(location), owner, unit);
}

// Linux XP2 RVA 0x2bcdc40
Id Routes::GetBestRouteToBuild(const Plot* p, Id owner, Id unit) const {
    if (!p || owner == -1) return -1;
    const auto& grants = map.build.game.grants;
    const auto& game = grants.game;
    const Id plot_owner = map.build.yields.plots.at(p->index).owner;
    Id best = -1, value = -1;
    for (Id i = 0; valid(definitions, i); ++i) {
        const auto& row = definitions[i];
        if (row.GetPlacementValue() <= value || !CanHaveRoute(p, i) ||
            (row.IsPlacementRequiresOwnedTile() && plot_owner != owner)) continue;
        if (row.era != -1) {
            const Id current = game.players.at(owner).era;
            if (current != row.era &&
                great_people::GetMaxEra(game.config.eras, current, row.era) == row.era) continue;
        }
        if ((unit == -1 && row.IsBuildOnlyWithUnit()) ||
            (row.tech != -1 && !grants.players.at(owner).techs.HasTech(grants.techs, row.tech))) continue;
        best = i;
        value = row.GetPlacementValue();
    }
    if (plot_owner == -1) return best;
    const Id level = GetImprovedRouteLevel(plot_owner);
    if (value < 0 || level <= 0) return best;
    // The second scan uses exact placement equality and the last non-unit-only match.
    const Id wanted = Id(Hash(value) + Hash(level));
    for (Id i = 0; valid(definitions, i); ++i) {
        const auto& row = definitions[i];
        if (!row.IsBuildOnlyWithUnit() && row.GetPlacementValue() == wanted) best = i;
    }
    return best;
}

// Linux XP2 RVA 0x2bcd420
void Routes::SetRouteType(Id x, Id y, Id type, Id player) {
    SetRouteType(map.build.yields.map.GetPlot(x, y), type, player);
}

// Linux XP2 RVA 0x2bcd5c0
void Routes::SetRouteType(PlotCoord location, Id type, Id player) {
    SetRouteType(map.build.yields.map.GetPlot(location), type, player);
}

// Linux XP2 RVA 0x2bcd460
void Routes::SetRouteType(const Plot* p, Id type, Id player) {
    if (!p) throw std::invalid_argument("route placement requires a plot");
    auto& route = map.routes.at(p->index);
    const Id old = route.GetRouteType();
    if (old == type) return;
    map.SetRoutePillaged(*p, false);
    if (old != -1 && !map.build.game.grants.game.visibility_disabled && map.build.plot_report)
        map.build.plot_report(0xc197426a, p->location, 0);
    route.type = std::int8_t(type);
    if (type == -1) {
        route_era[p->index] = -1;
        route.movement.bridged = false;
        route.movement.cost.reset();
    } else {
        if (!valid(definitions, type)) return;
        const auto& row = definitions[type];
        Id era = row.era;
        if (era == -1) {
            const auto& eras = map.build.game.grants.game.config.eras;
            const auto first = std::ranges::min_element(eras, {}, &initialization::Era::chronology);
            if (first != eras.end()) era = Id(first - eras.begin());
        }
        route_era[p->index] = std::int8_t(era);
        route.movement.bridged = row.IsSupportsBridges();
        route.movement.cost = row.movement_cost;
        RestoreVisualState(*p, true);
    }
    if (!world_builder_active) {
        auto& game = map.build.game.grants.game;
        if (game.game_attached) game.GetSignals().route_changed.Emit(p->location, type, player);
        if (route_changed) route_changed(p->location, type, player);
    }
}

// Linux XP2 RVA 0x2bce280
bool Routes::RestoreVisibility(const Plot& plot) const {
    const Id type = map.routes.at(plot.index).GetRouteType();
    if (type == -1) return true;
    const auto& game = map.build.game.grants.game;
    const auto* sight = game.visibility;
    if (!sight || sight->AreVisibilityUpdateMessagesDisabled()) return true;
    if (sight->GetRevealedRouteType(game.local_observer, plot.index) == type && map.build.plot_report) {
        const auto state = sight->GetVisibility(game.local_observer).GetRevealedState(plot.index);
        map.build.plot_report(0x33d8725a, plot.location, static_cast<Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2bce340
bool Routes::RestoreVisibility() const {
    const auto& grid = map.build.yields.map;
    for (Hash i = 0; i < grid.GetPlotCount(); ++i)
        RestoreVisibility(*grid.GetPlotUnchecked(Id(i)));
    return true;
}

// Linux XP2 RVA 0x2bce390
bool Routes::SwapVisibility(Id previous) const {
    if (previous == -1) return RestoreVisibility();
    const auto& game = map.build.game.grants.game;
    const Id observer = game.local_observer;
    const auto* sight = game.visibility;
    if (observer == previous || !sight) return true;
    const auto& current = sight->GetVisibility(observer);
    const auto& old = sight->GetVisibility(previous);
    const auto& grid = map.build.yields.map;
    for (Hash i = 0; i < grid.GetPlotCount(); ++i) {
        const Id type = map.routes.at(i).GetRouteType();
        if (type == -1) continue;
        const bool before = sight->GetRevealedRouteType(previous, i) == type;
        const auto old_state = old.GetRevealedState(i);
        const bool now = sight->GetRevealedRouteType(observer, i) == type;
        const auto state = current.GetRevealedState(i);
        if ((old_state != state || before != now) && map.build.plot_report)
            map.build.plot_report(0x33d8725a, grid.GetPlotXY(i), static_cast<Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2bcd6c0
bool Routes::RestoreVisualState(const Plot& p, bool all_directions) {
    const Id type = map.routes.at(p.index).GetRouteType();
    if (type == -1) return true;
    auto& game = map.build.game.grants.game;
    const Hash mask = all_directions ? 0x3f : 0x1c;
    if (calculate_connectivity) {
        const auto [high, low] = calculate_connectivity(p, mask);
        if (!game.visibility_disabled && connection_report)
            connection_report(0x5d0f4014, p.location, high, low);
    } else {
        if (map.connectivity) map.connectivity(p, mask);
        const auto bits = CalculateRouteConnectivity(&p, mask);
        if (!game.visibility_disabled && connection_report)
            connection_report(0x5d0f4014, p.location, bits.GetHighBits(), bits.GetLowBits());
    }
    auto* sight = game.visibility;
    if (!sight) return true;
    for (Id player : game.lists.alive) {
        if (sight->GetVisibility(player).IsVisible(p.location))
            sight->SetRevealedRouteType(player, p.index, type);
    }
    sight->SetRevealedRouteType(1000, p.index, type);
    const Id local = game.local_observer;
    if (!sight->AreVisibilityUpdateMessagesDisabled() &&
        sight->GetRevealedRouteType(local, p.index) == type && map.build.plot_report) {
        const auto state = sight->GetVisibility(local).GetRevealedState(p.index);
        map.build.plot_report(0x33d8725a, p.location, static_cast<Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2bcd940
routes::Connections Routes::CalculateRouteConnectivity(const Plot* p, Hash mask) const {
    routes::Connections bits;
    const auto& game = map.build.game.grants.game;
    const auto* geometry = game.map;
    if (!p || !geometry) return bits;

    // Snapshot all six directions before a neighbor report can change the map.
    std::array<Id, 6> types{};
    for (Id i = 0; i < 6; ++i) {
        const auto* q = geometry->GetAdjacentPlot(p->location, i);
        types[i] = q ? map.routes.at(q->index).GetRouteType() : -1;
    }
    for (Id i = 0; i < 6; ++i) {
        if (types[i] == -1) continue;
        bool paired = false;
        for (Id j = 0; j < 6; ++j) {
            if (j == i || types[j] == -1) continue;
            bits.SetConnection(i, j);
            paired = true;
        }
        const auto* q = geometry->GetAdjacentPlot(p->location, i);
        if (q && map.routes.at(q->index).GetRouteType() != -1 && (mask & (1u << i))) {
            const auto other = CalculateRouteConnectivity(q, 0);
            if (!game.visibility_disabled && connection_update)
                connection_update(q->location, other.GetHighBits(), other.GetLowBits());
        }
        if (!paired) {
            bits.SetBits(std::uint64_t(i + 1) << 60);
            break;
        }
    }
    return bits;
}

// Linux XP2 RVA 0x2bcdf00
Id Routes::GetBestRoutePossibleInGame() const {
    Id best = -1, value = -1;
    for (Id i = 0; valid(definitions, i); ++i) {
        const Id placement = definitions[i].GetPlacementValue();
        if (placement > value) {
            best = i;
            value = placement;
        }
    }
    return best;
}

// Linux XP2 RVA 0x2c066c0
void Routes::PlaceRoadAlongPath(const std::vector<Id>& path, Id player) {
    const auto* geometry = map.build.game.grants.game.map;
    if (path.empty() || !geometry) return;
    for (Id index : path) {
        const auto* p = geometry->GetPlot(index);
        if (!p) continue;
        const Id type = GetBestRouteToBuild(p, player, -1);
        if (type == -1 || !CanHaveRoute(p, type)) continue;
        const auto& road = map.routes.at(index);
        if (road.GetRouteType() != type || road.IsRoutePillaged())
            SetRouteType(p, type, player);
        if (!road.IsRoute()) continue;
        const auto bits = CalculateRouteConnectivity(p, 0x3f);
        if (connection_update) connection_update(p->location, bits.GetHighBits(), bits.GetLowBits());
    }
}

// Linux XP2 RVA 0x2bcdf80
void Routes::PlaceRouteForPlayer(trade::Manager& trade, const trade::CityTrade* from,
                                 const trade::CityTrade* to, Id player) {
    if (!from || !to || player == -1 || from->plot == to->plot ||
        !map.build.game.grants.game.game_attached) return;
    if (trade.HasExistingPath(from->key, to->key)) {
        if (const auto* path = trade.GetExistingPath(from->key, to->key))
            PlaceRoadAlongPath(*path, player);
        return;
    }
    trade::Path path;
    if (trade.FindNewPath(from->key, to->key, path)) {
        trade.graph.AddPathToCity(from->key, to->key, path);
        PlaceRoadAlongPath(path, player);
    }
}

// Linux XP2 RVA 0x2bce120
void Routes::UpgradePlayerRoutes(Id player) {
    const auto* geometry = map.build.game.grants.game.map;
    if (!geometry) return;
    const Id count = Id(geometry->GetPlotCount());
    for (Id index = 0; index < count; ++index) {
        const auto* p = geometry->GetPlot(index);
        if (!p || map.build.yields.plots.at(index).owner != player) continue;
        const auto& route = map.routes.at(index);
        if (!route.IsRoute()) continue;
        const Id type = GetBestRouteToBuild(p, player, -1);
        if (type == -1 || !CanHaveRoute(p, type)) continue;
        const bool pillaged = route.IsRoutePillaged();
        if (route.GetRouteType() == type) continue;
        SetRouteType(p, type, player);
        if (pillaged) map.SetRoutePillaged(*p, true);
    }
}

// Linux XP2 RVA 0x2bce500
bool Routes::HasTwoCitiesConnectedByRoute(PlotCoord start, Id type, Id player, CityPair& cities) const {
    cities.first.SetInvalid();
    cities.second.SetInvalid();
    const auto* geometry = map.build.game.grants.game.map;
    if (!geometry) return false;
    std::set<Id> visited;
    FindTwoCitiesConnectedByRoute(start, type, player, cities, visited, geometry);
    return cities.first.IsValid() && cities.second.IsValid();
}

// Linux XP2 RVA 0x2bce5f0
bool Routes::FindTwoCitiesConnectedByRoute(PlotCoord start, Id type, Id player, CityPair& cities,
                                           std::set<Id>& visited, const Map* geometry) const {
    if (cities.first.IsValid() && cities.second.IsValid()) return true;
    if (!geometry) return false;
    const auto* p = geometry->GetPlot(start);
    if (!p || !visited.insert(p->index).second) return false;
    const auto& yields = map.build.yields;
    const auto& plot = yields.plots.at(p->index);
    if (plot.IsCity(yields.defs)) {
        if (plot.owner == player) {
            if (!cities.first.IsValid()) cities.first = start;
            else {
                cities.second = start;
                return true;
            }
        }
    } else if (map.routes.at(p->index).GetRouteType() != type) {
        return false;
    }
    bool found = false;
    geometry->IterateNeighbors(p, 1, [&](const Plot* neighbor) {
        VisitRouteNeighbor(neighbor, found, type, player, cities, visited, geometry);
    });
    return found;
}

// Linux XP2 RVA 0x2bce900
void Routes::VisitRouteNeighbor(const Plot* p, bool& found, Id type, Id player, CityPair& cities,
                                std::set<Id>& visited, const Map* geometry) const {
    if (p && !found)
        found = FindTwoCitiesConnectedByRoute(p->location, type, player, cities, visited, geometry);
}

// Linux XP2 RVA 0x2d992d0
RouteParameters::RouteParameters(const Routes& routes) : routes(routes) {}

// Linux XP2 RVA 0x2d98db0
bool RouteParameters::Read(const unit_operations::Arguments& args) {
    const auto it = args.find(0x27394309);
    if (it != args.end()) route = routes.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2dc5420
BuildRoute::BuildRoute(Routes& routes) : BaseHandler(GetOperationHash()), routes(routes) {}

// Linux XP2 RVA 0x2dc5380
std::unique_ptr<BuildRoute> BuildRoute::Create(Routes& routes) {
    return std::make_unique<BuildRoute>(routes);
}

// Linux XP2 RVA 0x2dc5350
bool BuildRoute::Register(Registry& registry, Routes& routes) {
    return registry.Register(Create(routes));
}

// Linux XP2 RVA 0x2dc5d30
Hash BuildRoute::GetOperationHash() { return 0x06e68aef; }

// Linux XP2 RVA 0x2dc53f0
Id BuildRoute::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d991f0
std::shared_ptr<ops::Parameters> BuildRoute::MakeParameters() const {
    return std::make_shared<RouteParameters>(routes);
}

// Linux XP2 RVA 0x2d991c0
Id BuildRoute::GetRequestRouteType(const std::shared_ptr<ops::Parameters>& parameters) const {
    return parameters ? dynamic_cast<const RouteParameters&>(*parameters).route : -1;
}

// Linux XP2 RVA 0x2d991e0
void BuildRoute::SetAsRequestRouteType(const std::shared_ptr<ops::Parameters>& parameters, Id type) const {
    if (parameters) dynamic_cast<RouteParameters&>(*parameters).route = type;
}

// Linux XP2 RVA 0x2dc5c90
bool BuildRoute::MakeRequest(const Registry& registry, ops::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    return true;
}

// Linux XP2 RVA 0x2dc5450
bool BuildRoute::CanStart(const ops::Manager& manager, const ops::Operation&,
                          std::optional<PlotCoord> location, bool visible_only) const {
    auto& world = routes.map.build;
    const auto& unit = actor(world, manager);
    if (!unit.operations.location.IsValid()) return false;
    const Id type = routes.GetBestRouteToBuild(unit.operations.location, unit.owner, unit.type);
    if (!visible_only) {
        const auto* p = location ? world.yields.map.GetPlot(*location) : nullptr;
        if (type == -1 || !p || routes.map.routes.at(p->index).GetRouteType() == type ||
            !routes.CanHaveRoute(p, type)) return false;
    }
    for (auto [builder, route] : routes.builders) {
        if (!valid(world.game.grants.types, builder) || !valid(routes.definitions, route) ||
            builder != unit.type) continue;
        if (visible_only) return true;
        if (route != type) continue;
        const Id charges = GetBuildCharges(unit);
        const Id cost = routes.definitions[type].GetBuildWithUnitChargeCost();
        bool affordable = true;
        for (const auto& row : routes.costs) {
            if (row.route != type || !valid(world.yields.defs.resources, row.resource)) continue;
            const auto amount = account(world, unit.owner).GetResourceAmount(row.resource, ResourceOwnership::Owned);
            if (amount < row.GetBuildWithUnitCost()) affordable = false;
        }
        return charges >= cost && affordable;
    }
    return false;
}

// Linux XP2 RVA 0x2dc58f0
void BuildRoute::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& world = routes.map.build;
    auto& unit = actor(world, manager);
    world.ReportObserver(manager, unit);
    const Id type = routes.GetBestRouteToBuild(unit.operations.location, unit.owner, unit.type);
    if (type != -1) {
        routes.SetRouteType(unit.operations.location, type, unit.owner);
        manager.Send({ops::EventType::started, hash, type});
        const auto* local = world.GetLocalPlayerVisibility();
        if (local && world.game.grants.game.visibility->effects.team_visibility) {
            const TurnUnit view{manager.unit, unit.health, unit.operations, {}, nullptr,
                                unit.operations.location, unit.type};
            if (local->IsVisible(&view)) manager.Send({ops::EventType(0x981a9186), 0x5b4aebc1});
        }
        for (const auto& row : routes.costs) {
            if (row.route != type || !valid(world.yields.defs.resources, row.resource)) continue;
            const Id cost = row.GetBuildWithUnitCost();
            auto& stock = account(world, unit.owner);
            if (stock.GetResourceAmount(row.resource, ResourceOwnership::Owned) < cost) continue;
            stock.ChangeResourceAmount(row.resource, ResourceOwnership::Owned, Id(0u - Hash(cost)),
                                       world.players.at(unit.owner).effects);
            routes.climate.ConsumeResource(unit.owner, row.resource, cost, 2,
                                          world.game.grants.game.IsMajor(unit.owner));
        }
        const Id charges = routes.definitions[type].GetBuildWithUnitChargeCost();
        ChangeBuildCharges(unit, Id(0u - Hash(charges)), manager.effects);
        if (GetBuildCharges(unit) > 0 || fortify::IsCombat(manager.unit)) finish_moves(world, unit);
        else exhaust(world, manager, unit);
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2dc51a0
AdjacentParameters::AdjacentParameters(const World& world) : definitions{world} {
    improvement = 0; // A subsequent Read with no improvement sets -1.
}

// Linux XP2 RVA 0x2dc3bf0
bool AdjacentParameters::Read(const unit_operations::Arguments& args) {
    using namespace unit_operations;
    const auto it = args.find(key::improvement);
    improvement = it == args.end() ? -1 : definitions.GetIndex(it->second);
    SingleLocation::Read(args, key::x, key::y, target);
    return true;
}

// Linux XP2 RVA 0x2dc3cc0
BuildImprovementAdjacent::BuildImprovementAdjacent(World& world, Routes* routes)
    : BaseHandler(GetOperationHash()), world(world), routes(routes) {
    if (routes && &routes->map.build != &world)
        throw std::invalid_argument("adjacent construction and routes must share the map");
}

// Linux XP2 RVA 0x2dc3ae0
std::unique_ptr<BuildImprovementAdjacent> BuildImprovementAdjacent::Create(World& world, Routes* routes) {
    return std::make_unique<BuildImprovementAdjacent>(world, routes);
}

// Linux XP2 RVA 0x2dc3ab0
bool BuildImprovementAdjacent::Register(Registry& registry, World& world, Routes* routes) {
    return registry.Register(Create(world, routes));
}

// Linux XP2 RVA 0x2dc5180
Hash BuildImprovementAdjacent::GetOperationHash() { return 0x38541ac6; }

// Linux XP2 RVA 0x2dc3b20
Id BuildImprovementAdjacent::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc4c60
std::shared_ptr<ops::Parameters> BuildImprovementAdjacent::MakeParameters() const {
    return std::make_shared<AdjacentParameters>(world);
}

// Linux XP2 RVA 0x2dc4b70
bool BuildImprovementAdjacent::MakeRequest(const Registry& registry, Id type, PlotCoord target,
                                            ops::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    out.parameters->target = target;
    out.parameters->improvement = type;
    return true;
}

// Linux XP2 RVA 0x2dc4690
Id BuildImprovementAdjacent::GetImprovementReference(Id value) const {
    return world.GetImprovementReference(value);
}

// Linux XP2 RVA 0x2dc4e50
void BuildImprovementAdjacent::CollectAdjacent(const StartingUnit& unit, const Plot& source,
                                               const Plot& target, Id type, PlotCoord filter,
                                               AdjacentPreview& result) const {
    if (filter.IsValid() && filter != target.location) return;
    const auto& rules = world.yields;
    const auto append = [](std::vector<Id>& rows, Id id) {
        if (std::ranges::find(rows, id) == rows.end()) rows.push_back(id);
    };
    for (Id i = 0; valid(world.definitions, i); ++i) {
        if (type != -1 && type != i) continue;
        if (rules.plots.at(source.index).IsWater(rules.defs) !=
            rules.plots.at(target.index).IsWater(rules.defs)) continue;
        const auto& row = world.definitions[i];
        if (!world.Prerequisites(unit.owner, row.tech, row.civic) ||
            !std::ranges::any_of(row.units, [&](const BuildUnit& b) { return world.MatchesUnit(b, unit.type); }) ||
            !row.IsBuildOnAdjacentPlot() || !world.CanBuildImprovement(i, unit.owner, unit.type, false) ||
            !world.CanHaveImprovement(target, i, unit.owner, false)) continue;
        append(result.improvements, i);
        append(result.plots, target.index);
    }
}

bool BuildImprovementAdjacent::CanStart(const ops::Manager& manager, const ops::Operation& op,
                                         std::optional<PlotCoord> location, bool visible_only) const {
    return CanStart(manager, op, location, visible_only, nullptr);
}

// Linux XP2 RVA 0x2dc3cf0
bool BuildImprovementAdjacent::CanStart(const ops::Manager& manager, const ops::Operation& op,
                                         std::optional<PlotCoord> location, bool visible_only,
                                         AdjacentPreview* result) const {
    const auto& unit = actor(world, manager);
    if (GetBuildCharges(unit) <= 0 || !manager.unit.CanMove()) return false;
    const auto& rules = world.yields;
    const auto& map = rules.map;
    const auto* source = location ? map.GetPlot(*location) : nullptr;
    if (!source) return false;
    if (world.HasFallout(source->index) &&
        !world.can_work_fallout(rules.plots.at(source->index).owner, source->index)) return false;
    const Id key = op.parameters ? op.parameters->improvement : -1;
    const Id type = GetImprovementReference(key);
    const auto target = op.parameters ? op.parameters->target : PlotCoord{-9999, -9999};
    if (visible_only && type != -1) return world.definitions.at(type).IsBuildOnAdjacentPlot();
    if (type == -1 || !target.IsValid()) {
        if (!result) return false;
        result->improvements.clear();
        result->plots.clear();
        map.IterateRing(source->location.x, source->location.y, 1, [&](const Plot* p) {
            if (p) CollectAdjacent(unit, *source, *p, type, target, *result);
        });
        return !result->improvements.empty() && !result->plots.empty();
    }
    const auto* p = map.GetPlot(target);
    if (!p) return false;
    const auto& row = world.definitions.at(type);
    if (result) {
        const auto& def = rules.defs.improvements.at(type);
        for (const auto& change : def.changes) {
            const Id amount = rules.GetYieldFrom(key, change.yield, p, nullptr);
            if (amount > 0) result->yields.push_back({change.yield, amount});
        }
        world.Describe(*p, type, *result);
    }
    if (!world.Prerequisites(unit.owner, row.tech, -1)) {
        if (result) result->missing_tech = row.tech;
        return false;
    }
    if (!world.Prerequisites(unit.owner, -1, row.civic)) {
        if (result) result->missing_civic = row.civic;
        return false;
    }
    const movement::Grid grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()};
    if (!grid.IsAdjacentPlotCoord(target, unit.operations.location)) return false;
    if (const auto* current = map.GetPlot(unit.operations.location)) {
        if (rules.plots.at(current->index).IsWater(rules.defs) != rules.plots.at(p->index).IsWater(rules.defs))
            return false;
    }
    // A fully specified target bypasses the XP2 adjacency flag used in the two preview paths.
    return std::ranges::any_of(row.units, [&](const BuildUnit& b) { return world.MatchesUnit(b, unit.type); }) &&
           world.CanHaveImprovement(*p, type, unit.owner, false);
}

// Linux XP2 RVA 0x2dc4730
void BuildImprovementAdjacent::Start(ops::Manager& manager, const ops::Node& node,
                                     ops::StartData& data) const {
    auto& unit = actor(world, manager);
    world.ReportObserver(manager, unit);
    const Id type = GetImprovementReference(node.parameters ? node.parameters->improvement : -1);
    if (type != -1) {
        const auto& row = world.definitions.at(type);
        if (row.IsAllowImpassableMovement() && !routes)
            throw std::logic_error("impassable improvement requires a route builder");
        const auto& map = world.yields.map;
        const PlotCoord target = node.parameters->target;
        const Id direction = map.GetDirectionToPlot(target, unit.operations.location);
        world.SetImprovementType(map.GetPlot(target), type, unit.owner, direction, false);
        if (row.IsAllowImpassableMovement()) {
            const Id route = routes->GetBestRouteToBuild(target, unit.owner, unit.type);
            routes->SetRouteType(target, route, -1);
        }
        bool capture_owned;
        if (world.game.grants.players.at(unit.owner).culture.IsImprovementCultureBombTrigger(type, &capture_owned))
            world.culture_bomb(unit.operations.location, capture_owned);
        manager.Send({ops::EventType::started, hash, type});
        world.ReportBuild(manager, unit);
        const auto* current = map.GetPlot(unit.operations.location);
        if (!current) throw std::invalid_argument("adjacent construction requires a placed unit");
        (void)world.yields.GetVisibleResource(unit.owner, world.yields.plots.at(current->index).resource);
        if (row.fortification > 0) {
            auto& grants = world.game.grants;
            for (auto occupant : grants.occupants.GetUnits(target, 0)) {
                auto& other = grants.players.at(occupant.owner).units.at(occupant.id);
                fortify::SetFortifyTurns(other.operations, row.fortification);
                manager.effects.Send(other.owner, other.id, {static_cast<ops::EventType>(0xf90fc0eb)});
            }
        }
        if (const auto* p = map.GetPlot(target)) {
            if (auto* city = world.CityAt(*p)) {
                auto inputs = world.game.workers(*city);
                inputs.city = city->key;
                city->citizens.ReallocateCitizens(city->city, inputs);
                if (world.city_report) world.city_report(0xe808a01e, city->key);
            }
        }
        ChangeBuildCharges(unit, -1, manager.effects);
        if (GetBuildCharges(unit) > 0) finish_moves(world, unit);
        else if (manager.unit.embarked || !fortify::IsCombat(manager.unit)) exhaust(world, manager, unit);
        data.action = true;
    }
    data.remove = true;
}

} // namespace c6::builder

#if 0 // XP2 scaffold
// GameCore::Definition::Route
// XP2 pending 0x226d110
c6::builder::Route::Route() {
    throw "TODO: reconstruct 0x226d110";
}
// XP2 pending 0x227ffe0
c6::builder::Route::~Route() {
    throw "TODO: reconstruct 0x227ffe0";
}
// XP2 pending 0x2280030
c6::builder::Route::~Route() {
    throw "TODO: reconstruct 0x2280030";
}
// XP2 pending 0x23205f0
int32 c6::builder::Route::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x23205f0";
}
// XP2 pending 0x226d1b0
void c6::builder::Route::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x226d1b0";
}
// XP2 pending 0x261fb00
uint32 c6::builder::Route::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x261fb00";
}
// XP2 pending 0x2300a70
void c6::builder::Route::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x2300a70";
}
// XP2 pending 0x2300fa0
uint32 c6::builder::Route::GetTypeHash() const {
    throw "TODO: reconstruct 0x2300fa0";
}
// XP2 pending 0x231e0d0
const char * c6::builder::Route::GetTypeName() const {
    throw "TODO: reconstruct 0x231e0d0";
}
// XP2 pending 0x2216840
void c6::builder::Route::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x2216840";
}
// XP2 pending 0x2b98630
float c6::builder::Route::GetMovementCost() const {
    throw "TODO: reconstruct 0x2b98630";
}
// XP2 pending 0x226d1c0
void c6::builder::Route::SetMovementCost(float movementCost) {
    throw "TODO: reconstruct 0x226d1c0";
}
// XP2 pending 0x295bdd0
const char * c6::builder::Route::GetName() const {
    throw "TODO: reconstruct 0x295bdd0";
}
// XP2 pending 0x2216860
void c6::builder::Route::SetName(const char * name) {
    throw "TODO: reconstruct 0x2216860";
}
// XP2 pending 0x226d1d0
void c6::builder::Route::SetIsPlacementRequiresOwnedTile(bool placementRequiresOwnedTile) {
    throw "TODO: reconstruct 0x226d1d0";
}
// XP2 pending 0x226d1e0
void c6::builder::Route::SetIsPlacementRequiresRoutePresent(bool placementRequiresRoutePresent) {
    throw "TODO: reconstruct 0x226d1e0";
}
// XP2 pending 0x226d1f0
void c6::builder::Route::SetPlacementValue(int32 placementValue) {
    throw "TODO: reconstruct 0x226d1f0";
}
// XP2 pending 0x2216880
void c6::builder::Route::SetPrereqEra(const char * prereqEra) {
    throw "TODO: reconstruct 0x2216880";
}
// XP2 pending 0x2bcead0
uint32 c6::builder::Route::GetRouteTypeHash() const {
    throw "TODO: reconstruct 0x2bcead0";
}
// XP2 pending 0x22168e0
void c6::builder::Route::SetRouteType(const char * routeType) {
    throw "TODO: reconstruct 0x22168e0";
}
// XP2 pending 0x226d200
void c6::builder::Route::SetIsSupportsBridges(bool supportsBridges) {
    throw "TODO: reconstruct 0x226d200";
}
// XP2 pending 0x2b98620
const GameCore::Definition::Era * c6::builder::Route::GetPrereqEraReference() const {
    throw "TODO: reconstruct 0x2b98620";
}
// XP2 pending 0x2320610
void c6::builder::Route::SetPrereqEraReference(const GameCore::Definition::Era * prereqEraReference) {
    throw "TODO: reconstruct 0x2320610";
}
// XP2 pending 0x2320900
void c6::builder::Route::SetValidBuildUnits(GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    throw "TODO: reconstruct 0x2320900";
}
// XP2 pending 0x231e0a0
void c6::builder::Route::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231e0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ResourceCost
// XP2 pending 0x226d440
c6::builder::RouteCost::RouteCost() {
    throw "TODO: reconstruct 0x226d440";
}
// XP2 pending 0x2280080
c6::builder::RouteCost::~RouteCost() {
    throw "TODO: reconstruct 0x2280080";
}
// XP2 pending 0x22800b0
c6::builder::RouteCost::~RouteCost() {
    throw "TODO: reconstruct 0x22800b0";
}
// XP2 pending 0x23209b0
int32 c6::builder::RouteCost::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x23209b0";
}
// XP2 pending 0x226d4a0
void c6::builder::RouteCost::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x226d4a0";
}
// XP2 pending 0x2301280
void c6::builder::RouteCost::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x2301280";
}
// XP2 pending 0x226d4b0
void c6::builder::RouteCost::SetBuildWithUnitCost(int32 buildWithUnitCost) {
    throw "TODO: reconstruct 0x226d4b0";
}
// XP2 pending 0x2216ae0
void c6::builder::RouteCost::SetResourceType(const char * resourceType) {
    throw "TODO: reconstruct 0x2216ae0";
}
// XP2 pending 0x2216b00
void c6::builder::RouteCost::SetRouteType(const char * routeType) {
    throw "TODO: reconstruct 0x2216b00";
}
// XP2 pending 0x2dc5d80
const GameCore::Definition::Resource * c6::builder::RouteCost::GetResourceReference() const {
    throw "TODO: reconstruct 0x2dc5d80";
}
// XP2 pending 0x23209d0
void c6::builder::RouteCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    throw "TODO: reconstruct 0x23209d0";
}
// XP2 pending 0x2dc5d70
const GameCore::Definition::Route * c6::builder::RouteCost::GetRouteReference() const {
    throw "TODO: reconstruct 0x2dc5d70";
}
// XP2 pending 0x2320a50
void c6::builder::RouteCost::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    throw "TODO: reconstruct 0x2320a50";
}
// XP2 pending 0x231e100
void c6::builder::RouteCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    throw "TODO: reconstruct 0x231e100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_XP2
// XP2 pending 0x226d930
c6::builder::Route::Route() {
    throw "TODO: reconstruct 0x226d930";
}
// XP2 pending 0x2280120
c6::builder::Route::~Route() {
    throw "TODO: reconstruct 0x2280120";
}
// XP2 pending 0x2280150
c6::builder::Route::~Route() {
    throw "TODO: reconstruct 0x2280150";
}
// XP2 pending 0x2320ad0
int32 c6::builder::Route::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2320ad0";
}
// XP2 pending 0x226d990
void c6::builder::Route::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x226d990";
}
// XP2 pending 0x2189e60
uint32 c6::builder::Route::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x2189e60";
}
// XP2 pending 0x23018a0
void c6::builder::Route::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x23018a0";
}
// XP2 pending 0x2301dd0
uint32 c6::builder::Route::GetTypeHash() const {
    throw "TODO: reconstruct 0x2301dd0";
}
// XP2 pending 0x231e190
const char * c6::builder::Route::GetTypeName() const {
    throw "TODO: reconstruct 0x231e190";
}
// XP2 pending 0x226d9a0
void c6::builder::Route::SetIsBuildOnlyWithUnit(bool buildOnlyWithUnit) {
    throw "TODO: reconstruct 0x226d9a0";
}
// XP2 pending 0x226d9b0
void c6::builder::Route::SetBuildWithUnitChargeCost(int32 buildWithUnitChargeCost) {
    throw "TODO: reconstruct 0x226d9b0";
}
// XP2 pending 0x2216d00
void c6::builder::Route::SetPrereqTech(const char * prereqTech) {
    throw "TODO: reconstruct 0x2216d00";
}
// XP2 pending 0x2216d60
void c6::builder::Route::SetRouteType(const char * routeType) {
    throw "TODO: reconstruct 0x2216d60";
}
// XP2 pending 0x2189e50
const GameCore::Definition::Technology * c6::builder::Route::GetPrereqTechReference() const {
    throw "TODO: reconstruct 0x2189e50";
}
// XP2 pending 0x2320af0
void c6::builder::Route::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    throw "TODO: reconstruct 0x2320af0";
}
// XP2 pending 0x2320b20
void c6::builder::Route::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    throw "TODO: reconstruct 0x2320b20";
}
// XP2 pending 0x231e160
void c6::builder::Route::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231e160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Route::Builder
// XP2 pending 0x2bcd8d0
void c6::builder::Routes::SetRoutePillaged(int iX, int iY, bool bPillaged) {
    throw "TODO: reconstruct 0x2bcd8d0";
}
// XP2 pending 0x2bce230
bool c6::builder::Routes::RestoreVisualState() {
    throw "TODO: reconstruct 0x2bce230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildRoute
// XP2 pending 0x2d99380
c6::builder::BuildRoute::~BuildRoute() {
    throw "TODO: reconstruct 0x2d99380";
}
// XP2 pending 0x2d98c90
void c6::builder::BuildRoute::Register() {
    throw "TODO: reconstruct 0x2d98c90";
}
// XP2 pending 0x2d98cc0
GameCore::Unit::Operations::BuildRoute * c6::builder::BuildRoute::Create() {
    throw "TODO: reconstruct 0x2d98cc0";
}
// XP2 pending 0x2d99280
GameCore::Unit::Operations::Types::TypeHash c6::builder::BuildRoute::GetOperationHash() {
    throw "TODO: reconstruct 0x2d99280";
}
// XP2 pending 0x2d98d00
GameCore::UnitOperationTypes c6::builder::BuildRoute::GetOperationType() {
    throw "TODO: reconstruct 0x2d98d00";
}
// XP2 pending 0x2d98e40
c6::builder::BuildRoute::BuildRoute() {
    throw "TODO: reconstruct 0x2d98e40";
}
// XP2 pending 0x2d98e70
bool c6::builder::BuildRoute::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    throw "TODO: reconstruct 0x2d98e70";
}
// XP2 pending 0x2d98fc0
void c6::builder::BuildRoute::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    throw "TODO: reconstruct 0x2d98fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildRoute::ClassParameters
// XP2 pending 0x2d99360
c6::builder::RouteParameters::~RouteParameters() {
    throw "TODO: reconstruct 0x2d99360";
}
// XP2 pending 0x2d98de0
AutoVariableString c6::builder::RouteParameters::toString() const {
    throw "TODO: reconstruct 0x2d98de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::PlantForest
// XP2 pending 0x2da6690
c6::builder::PlantForest::~PlantForest() {
    throw "TODO: reconstruct 0x2da6690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RemoveImprovement
// XP2 pending 0x2daa0a0
c6::builder::RemoveImprovement::~RemoveImprovement() {
    throw "TODO: reconstruct 0x2daa0a0";
}
// XP2 pending 0x2da9d20
void c6::builder::RemoveImprovement::Register() {
    throw "TODO: reconstruct 0x2da9d20";
}
// XP2 pending 0x2da9d50
GameCore::Unit::Operations::RemoveImprovement * c6::builder::RemoveImprovement::Create() {
    throw "TODO: reconstruct 0x2da9d50";
}
// XP2 pending 0x2daa090
GameCore::Unit::Operations::Types::TypeHash c6::builder::RemoveImprovement::GetOperationHash() {
    throw "TODO: reconstruct 0x2daa090";
}
// XP2 pending 0x2da9d90
GameCore::UnitOperationTypes c6::builder::RemoveImprovement::GetOperationType() {
    throw "TODO: reconstruct 0x2da9d90";
}
// XP2 pending 0x2da9dc0
c6::builder::RemoveImprovement::RemoveImprovement() {
    throw "TODO: reconstruct 0x2da9dc0";
}
// XP2 pending 0x2da9df0
bool c6::builder::RemoveImprovement::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    throw "TODO: reconstruct 0x2da9df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildImprovementAdjacent
// XP2 pending 0x2dc5260
c6::builder::BuildImprovementAdjacent::~BuildImprovementAdjacent() {
    throw "TODO: reconstruct 0x2dc5260";
}
// XP2 pending 0x2dc5280
c6::builder::BuildImprovementAdjacent::ClassParameters * c6::builder::BuildImprovementAdjacent::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2dc5280";
}
// XP2 pending 0x2dc5290
const c6::builder::BuildImprovementAdjacent::ClassParameters * c6::builder::BuildImprovementAdjacent::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2dc5290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::ClassParameters
// XP2 pending 0x2dc5240
c6::builder::AdjacentParameters::~AdjacentParameters() {
    throw "TODO: reconstruct 0x2dc5240";
}
// XP2 pending 0x2dc3c50
AutoVariableString c6::builder::AdjacentParameters::toString() const {
    throw "TODO: reconstruct 0x2dc3c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildRoute
// XP2 pending 0x2dc5da0
c6::builder::BuildRoute::~BuildRoute() {
    throw "TODO: reconstruct 0x2dc5da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::RemoveImprovement
// XP2 pending 0x2dc7b40
c6::builder::RemoveImprovement::~RemoveImprovement() {
    throw "TODO: reconstruct 0x2dc7b40";
}
#endif // XP2 scaffold
