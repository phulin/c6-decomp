#include "c6/builder/builder_operations.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/fortify/fortify.hpp"
#include "c6/great_people/great_people.hpp"
#include "c6/pillage.hpp"
#include "c6/terrain/terrain.hpp"
#include "c6/trade/trade.hpp"
#include "c6/unit_activation.hpp"
#include "c6/unit_pillage/unit_pillage.hpp"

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
        route.movement.cost = row.movement_cost ? std::optional{row.GetMovementCost()} : std::nullopt;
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

namespace c6 {

// Linux XP2 RVA 0x2dc5280
builder::AdjacentParameters* builder::BuildImprovementAdjacent::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<builder::AdjacentParameters*>(parameters);
}

// Linux XP2 RVA 0x2dc5290
const builder::AdjacentParameters* builder::BuildImprovementAdjacent::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const builder::AdjacentParameters*>(parameters);
}

}  // namespace c6

namespace c6::builder {

// XP2 pending 0x2216840
void Route::SetDescription(const char * description) {
    /* XP2 assembly
    0x2216840: add    rdi,0x28
    0x2216844: test   rsi,rsi
    0x2216847: je     221684e
    0x2216849: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221684e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2216840);
}

// XP2 pending 0x2216860
void Route::SetName(const char * name) {
    /* XP2 assembly
    0x2216860: add    rdi,0x30
    0x2216864: test   rsi,rsi
    0x2216867: je     221686e
    0x2216869: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221686e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2216860);
}

// XP2 pending 0x2216880
void Route::SetPrereqEra(const char * prereqEra) {
    /* XP2 assembly
    0x2216880: push   r14
    0x2216882: push   rbx
    0x2216883: push   rax
    0x2216884: mov    rbx,rdi
    0x2216887: test   rsi,rsi
    0x221688a: je     22168b6
    0x221688c: mov    r14,rsp
    0x221688f: mov    rdi,r14
    0x2216892: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2216897: add    rbx,0x40
    0x221689b: mov    rdi,rbx
    0x221689e: mov    rsi,r14
    0x22168a1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22168a6: mov    rdi,rsp
    0x22168a9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22168ae: add    rsp,0x8
    0x22168b2: pop    rbx
    0x22168b3: pop    r14
    0x22168b5: ret
    0x22168b6: add    rbx,0x40
    0x22168ba: mov    rdi,rbx
    0x22168bd: add    rsp,0x8
    0x22168c1: pop    rbx
    0x22168c2: pop    r14
    0x22168c4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22168c9: mov    rbx,rax
    0x22168cc: mov    rdi,rsp
    0x22168cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22168d4: mov    rdi,rbx
    0x22168d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2216880);
}

// XP2 pending 0x22168e0
void Route::SetRouteType(const char * routeType) {
    /* XP2 assembly
    0x22168e0: push   r14
    0x22168e2: push   rbx
    0x22168e3: push   rax
    0x22168e4: mov    rbx,rsi
    0x22168e7: mov    r14,rdi
    0x22168ea: lea    rdi,[r14+0x38]
    0x22168ee: test   rbx,rbx
    0x22168f1: je     2216905
    0x22168f3: mov    rsi,rbx
    0x22168f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22168fb: mov    rdi,rbx
    0x22168fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2216903: jmp    221690c
    0x2216905: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221690a: xor    eax,eax
    0x221690c: mov    DWORD PTR [r14+0x18],eax
    0x2216910: add    rsp,0x8
    0x2216914: pop    rbx
    0x2216915: pop    r14
    0x2216917: ret
    */
    ::xp2::unimplemented(0x22168e0);
}

// XP2 pending 0x226d110
void Route::Construct() {
    /* XP2 assembly
    0x226d110: push   r15
    0x226d112: push   r14
    0x226d114: push   r13
    0x226d116: push   r12
    0x226d118: push   rbx
    0x226d119: mov    rbx,rdi
    0x226d11c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226d121: mov    rax,QWORD PTR [rip+0x18aeb20]        # 3b1bc48 <vtable for GameCore::Definition::Route+0xf48a0>
    0x226d128: add    rax,0x10
    0x226d12c: mov    QWORD PTR [rbx],rax
    0x226d12f: lea    r14,[rbx+0x28]
    0x226d133: mov    rdi,r14
    0x226d136: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d13b: lea    r15,[rbx+0x30]
    0x226d13f: mov    rdi,r15
    0x226d142: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d147: lea    r13,[rbx+0x38]
    0x226d14b: mov    rdi,r13
    0x226d14e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d153: lea    rdi,[rbx+0x40]
    0x226d157: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226d15c: add    rbx,0x60
    0x226d160: mov    rdi,rbx
    0x226d163: pop    rbx
    0x226d164: pop    r12
    0x226d166: pop    r13
    0x226d168: pop    r14
    0x226d16a: pop    r15
    0x226d16c: jmp    1fa6a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::DefinitionReferenceCollection()@plt>
    0x226d171: mov    r12,rax
    0x226d174: mov    rdi,r13
    0x226d177: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d17c: jmp    226d181
    0x226d17e: mov    r12,rax
    0x226d181: mov    rdi,r15
    0x226d184: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d189: jmp    226d18e
    0x226d18b: mov    r12,rax
    0x226d18e: mov    rdi,r14
    0x226d191: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d196: jmp    226d19b
    0x226d198: mov    r12,rax
    0x226d19b: mov    rdi,rbx
    0x226d19e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226d1a3: mov    rdi,r12
    0x226d1a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226d110);
}

// XP2 pending 0x226d1b0
void Route::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226d1b0: mov    DWORD PTR [rdi+0x10],esi
    0x226d1b3: ret
    */
    ::xp2::unimplemented(0x226d1b0);
}

// XP2 pending 0x226d1c0
void Route::SetMovementCost(float movementCost) {
    /* XP2 assembly
    0x226d1c0: movss  DWORD PTR [rdi+0x20],xmm0
    0x226d1c5: ret
    */
    ::xp2::unimplemented(0x226d1c0);
}

// XP2 pending 0x226d1d0
void Route::SetIsPlacementRequiresOwnedTile(bool placementRequiresOwnedTile) {
    /* XP2 assembly
    0x226d1d0: mov    al,BYTE PTR [rdi+0x50]
    0x226d1d3: and    al,0xfe
    0x226d1d5: or     al,sil
    0x226d1d8: mov    BYTE PTR [rdi+0x50],al
    0x226d1db: ret
    */
    ::xp2::unimplemented(0x226d1d0);
}

// XP2 pending 0x226d1e0
void Route::SetIsPlacementRequiresRoutePresent(bool placementRequiresRoutePresent) {
    /* XP2 assembly
    0x226d1e0: mov    al,BYTE PTR [rdi+0x50]
    0x226d1e3: add    sil,sil
    0x226d1e6: and    al,0xfd
    0x226d1e8: or     al,sil
    0x226d1eb: mov    BYTE PTR [rdi+0x50],al
    0x226d1ee: ret
    */
    ::xp2::unimplemented(0x226d1e0);
}

// XP2 pending 0x226d1f0
void Route::SetPlacementValue(int32_t placementValue) {
    /* XP2 assembly
    0x226d1f0: mov    DWORD PTR [rdi+0x1c],esi
    0x226d1f3: ret
    */
    ::xp2::unimplemented(0x226d1f0);
}

// XP2 pending 0x226d200
void Route::SetIsSupportsBridges(bool supportsBridges) {
    /* XP2 assembly
    0x226d200: mov    al,BYTE PTR [rdi+0x50]
    0x226d203: shl    sil,0x2
    0x226d207: and    al,0xfb
    0x226d209: or     al,sil
    0x226d20c: mov    BYTE PTR [rdi+0x50],al
    0x226d20f: ret
    */
    ::xp2::unimplemented(0x226d200);
}

// XP2 pending 0x227ffe0
// XP2 pending 0x2280030
void Route::Destruct() {
    /* XP2 assembly
    0x227ffe0: push   rbx
    0x227ffe1: mov    rbx,rdi
    0x227ffe4: mov    rax,QWORD PTR [rip+0x189bc5d]        # 3b1bc48 <vtable for GameCore::Definition::Route+0xf48a0>
    0x227ffeb: add    rax,0x10
    0x227ffef: mov    QWORD PTR [rbx],rax
    0x227fff2: lea    rdi,[rbx+0x60]
    0x227fff6: call   1fa8250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::~DefinitionReferenceCollection()@plt>
    0x227fffb: lea    rdi,[rbx+0x40]
    0x227ffff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280004: lea    rdi,[rbx+0x38]
    0x2280008: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228000d: lea    rdi,[rbx+0x30]
    0x2280011: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280016: lea    rdi,[rbx+0x28]
    0x228001a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228001f: mov    rdi,rbx
    0x2280022: pop    rbx
    0x2280023: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280030: push   rbx
    0x2280031: mov    rbx,rdi
    0x2280034: call   1eead10 <GameCore::Definition::Route::~Route()@plt>
    0x2280039: mov    rdi,rbx
    0x228003c: pop    rbx
    0x228003d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ffe0);
}

// XP2 pending 0x2300a70
void Route::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2300a70: mov    DWORD PTR [rdi+0x14],esi
    0x2300a73: ret
    */
    ::xp2::unimplemented(0x2300a70);
}

// XP2 pending 0x231e0a0
void Route::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e0a0: push   r14
    0x231e0a2: push   rbx
    0x231e0a3: push   rax
    0x231e0a4: mov    r14,rsi
    0x231e0a7: mov    rbx,rdi
    0x231e0aa: call   1e52b20 <GameCore::Definition::Route::GetTypeName() const@plt>
    0x231e0af: mov    rdi,rbx
    0x231e0b2: mov    rsi,r14
    0x231e0b5: mov    rdx,rax
    0x231e0b8: add    rsp,0x8
    0x231e0bc: pop    rbx
    0x231e0bd: pop    r14
    0x231e0bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231e0a0);
}

// XP2 pending 0x23205f0
int32_t Route::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23205f0: mov    eax,DWORD PTR [rdi+0x10]
    0x23205f3: ret
    */
    ::xp2::unimplemented(0x23205f0);
}

// XP2 pending 0x2320610
void Route::SetPrereqEraReference(const GameCore::Definition::Era * prereqEraReference) {
    /* XP2 assembly
    0x2320610: mov    QWORD PTR [rdi+0x58],rsi
    0x2320614: ret
    */
    ::xp2::unimplemented(0x2320610);
}

// XP2 pending 0x2320900
void Route::SetValidBuildUnits(GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    /* XP2 assembly
    0x2320900: add    rdi,0x60
    0x2320904: jmp    1f176c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>&&)@plt>
    */
    ::xp2::unimplemented(0x2320900);
}

// XP2 pending 0x295bdd0
const char * Route::GetName() const {
    /* XP2 assembly
    0x295bdd0: add    rdi,0x30
    0x295bdd4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295bdd0);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2216ae0
void RouteCost::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2216ae0: add    rdi,0x20
    0x2216ae4: test   rsi,rsi
    0x2216ae7: je     2216aee
    0x2216ae9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216aee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2216ae0);
}

// XP2 pending 0x2216b00
void RouteCost::SetRouteType(const char * routeType) {
    /* XP2 assembly
    0x2216b00: add    rdi,0x28
    0x2216b04: test   rsi,rsi
    0x2216b07: je     2216b0e
    0x2216b09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216b0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2216b00);
}

// XP2 pending 0x226d440
void RouteCost::Construct() {
    /* XP2 assembly
    0x226d440: push   r15
    0x226d442: push   r14
    0x226d444: push   rbx
    0x226d445: mov    rbx,rdi
    0x226d448: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226d44d: mov    rax,QWORD PTR [rip+0x1899d2c]        # 3b07180 <vtable for GameCore::Definition::Route_ResourceCost+0xdfd98>
    0x226d454: add    rax,0x10
    0x226d458: mov    QWORD PTR [rbx],rax
    0x226d45b: lea    r14,[rbx+0x20]
    0x226d45f: mov    rdi,r14
    0x226d462: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d467: lea    rdi,[rbx+0x28]
    0x226d46b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d470: pop    rbx
    0x226d471: pop    r14
    0x226d473: pop    r15
    0x226d475: ret
    0x226d476: mov    r15,rax
    0x226d479: mov    rdi,r14
    0x226d47c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d481: jmp    226d486
    0x226d483: mov    r15,rax
    0x226d486: mov    rdi,rbx
    0x226d489: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226d48e: mov    rdi,r15
    0x226d491: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226d440);
}

// XP2 pending 0x226d4a0
void RouteCost::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226d4a0: mov    DWORD PTR [rdi+0x10],esi
    0x226d4a3: ret
    */
    ::xp2::unimplemented(0x226d4a0);
}

// XP2 pending 0x226d4b0
void RouteCost::SetBuildWithUnitCost(int32_t buildWithUnitCost) {
    /* XP2 assembly
    0x226d4b0: mov    DWORD PTR [rdi+0x18],esi
    0x226d4b3: ret
    */
    ::xp2::unimplemented(0x226d4b0);
}

// XP2 pending 0x2280080
// XP2 pending 0x22800b0
void RouteCost::Destruct() {
    /* XP2 assembly
    0x2280080: push   rbx
    0x2280081: mov    rbx,rdi
    0x2280084: mov    rax,QWORD PTR [rip+0x18870f5]        # 3b07180 <vtable for GameCore::Definition::Route_ResourceCost+0xdfd98>
    0x228008b: add    rax,0x10
    0x228008f: mov    QWORD PTR [rbx],rax
    0x2280092: lea    rdi,[rbx+0x28]
    0x2280096: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228009b: lea    rdi,[rbx+0x20]
    0x228009f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22800a4: mov    rdi,rbx
    0x22800a7: pop    rbx
    0x22800a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22800b0: push   rbx
    0x22800b1: mov    rbx,rdi
    0x22800b4: call   1f55cf0 <GameCore::Definition::Route_ResourceCost::~Route_ResourceCost()@plt>
    0x22800b9: mov    rdi,rbx
    0x22800bc: pop    rbx
    0x22800bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280080);
}

// XP2 pending 0x2301280
void RouteCost::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2301280: mov    DWORD PTR [rdi+0x14],esi
    0x2301283: ret
    */
    ::xp2::unimplemented(0x2301280);
}

// XP2 pending 0x231e100
void RouteCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e100: ret
    */
    ::xp2::unimplemented(0x231e100);
}

// XP2 pending 0x23209b0
int32_t RouteCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23209b0: mov    eax,DWORD PTR [rdi+0x10]
    0x23209b3: ret
    */
    ::xp2::unimplemented(0x23209b0);
}

// XP2 pending 0x23209d0
void RouteCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23209d0: mov    QWORD PTR [rdi+0x30],rsi
    0x23209d4: ret
    */
    ::xp2::unimplemented(0x23209d0);
}

// XP2 pending 0x2320a50
void RouteCost::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320a50: mov    QWORD PTR [rdi+0x38],rsi
    0x2320a54: ret
    */
    ::xp2::unimplemented(0x2320a50);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2189e60
uint32_t RouteXP2::GetCollectionIndex() const {
    /* XP2 assembly
    0x2189e60: mov    eax,DWORD PTR [rdi+0x14]
    0x2189e63: ret
    */
    ::xp2::unimplemented(0x2189e60);
}

// XP2 pending 0x2216d00
void RouteXP2::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2216d00: push   r14
    0x2216d02: push   rbx
    0x2216d03: push   rax
    0x2216d04: mov    rbx,rdi
    0x2216d07: test   rsi,rsi
    0x2216d0a: je     2216d36
    0x2216d0c: mov    r14,rsp
    0x2216d0f: mov    rdi,r14
    0x2216d12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2216d17: add    rbx,0x28
    0x2216d1b: mov    rdi,rbx
    0x2216d1e: mov    rsi,r14
    0x2216d21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2216d26: mov    rdi,rsp
    0x2216d29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2216d2e: add    rsp,0x8
    0x2216d32: pop    rbx
    0x2216d33: pop    r14
    0x2216d35: ret
    0x2216d36: add    rbx,0x28
    0x2216d3a: mov    rdi,rbx
    0x2216d3d: add    rsp,0x8
    0x2216d41: pop    rbx
    0x2216d42: pop    r14
    0x2216d44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2216d49: mov    rbx,rax
    0x2216d4c: mov    rdi,rsp
    0x2216d4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2216d54: mov    rdi,rbx
    0x2216d57: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2216d00);
}

// XP2 pending 0x2216d60
void RouteXP2::SetRouteType(const char * routeType) {
    /* XP2 assembly
    0x2216d60: push   r14
    0x2216d62: push   rbx
    0x2216d63: push   rax
    0x2216d64: mov    rbx,rsi
    0x2216d67: mov    r14,rdi
    0x2216d6a: lea    rdi,[r14+0x20]
    0x2216d6e: test   rbx,rbx
    0x2216d71: je     2216d85
    0x2216d73: mov    rsi,rbx
    0x2216d76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216d7b: mov    rdi,rbx
    0x2216d7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2216d83: jmp    2216d8c
    0x2216d85: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2216d8a: xor    eax,eax
    0x2216d8c: mov    DWORD PTR [r14+0x18],eax
    0x2216d90: add    rsp,0x8
    0x2216d94: pop    rbx
    0x2216d95: pop    r14
    0x2216d97: ret
    */
    ::xp2::unimplemented(0x2216d60);
}

// XP2 pending 0x226d930
void RouteXP2::Construct() {
    /* XP2 assembly
    0x226d930: push   r15
    0x226d932: push   r14
    0x226d934: push   rbx
    0x226d935: mov    rbx,rdi
    0x226d938: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226d93d: mov    rax,QWORD PTR [rip+0x18a3664]        # 3b10fa8 <vtable for GameCore::Definition::Route_XP2+0xe9b40>
    0x226d944: add    rax,0x10
    0x226d948: mov    QWORD PTR [rbx],rax
    0x226d94b: lea    r14,[rbx+0x20]
    0x226d94f: mov    rdi,r14
    0x226d952: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d957: lea    rdi,[rbx+0x28]
    0x226d95b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226d960: pop    rbx
    0x226d961: pop    r14
    0x226d963: pop    r15
    0x226d965: ret
    0x226d966: mov    r15,rax
    0x226d969: mov    rdi,r14
    0x226d96c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d971: jmp    226d976
    0x226d973: mov    r15,rax
    0x226d976: mov    rdi,rbx
    0x226d979: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226d97e: mov    rdi,r15
    0x226d981: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226d930);
}

// XP2 pending 0x226d990
void RouteXP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226d990: mov    DWORD PTR [rdi+0x10],esi
    0x226d993: ret
    */
    ::xp2::unimplemented(0x226d990);
}

// XP2 pending 0x226d9a0
void RouteXP2::SetIsBuildOnlyWithUnit(bool buildOnlyWithUnit) {
    /* XP2 assembly
    0x226d9a0: mov    al,BYTE PTR [rdi+0x38]
    0x226d9a3: and    al,0xfe
    0x226d9a5: or     al,sil
    0x226d9a8: mov    BYTE PTR [rdi+0x38],al
    0x226d9ab: ret
    */
    ::xp2::unimplemented(0x226d9a0);
}

// XP2 pending 0x226d9b0
void RouteXP2::SetBuildWithUnitChargeCost(int32_t buildWithUnitChargeCost) {
    /* XP2 assembly
    0x226d9b0: mov    DWORD PTR [rdi+0x1c],esi
    0x226d9b3: ret
    */
    ::xp2::unimplemented(0x226d9b0);
}

// XP2 pending 0x2280120
// XP2 pending 0x2280150
void RouteXP2::Destruct() {
    /* XP2 assembly
    0x2280120: push   rbx
    0x2280121: mov    rbx,rdi
    0x2280124: mov    rax,QWORD PTR [rip+0x1890e7d]        # 3b10fa8 <vtable for GameCore::Definition::Route_XP2+0xe9b40>
    0x228012b: add    rax,0x10
    0x228012f: mov    QWORD PTR [rbx],rax
    0x2280132: lea    rdi,[rbx+0x28]
    0x2280136: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228013b: lea    rdi,[rbx+0x20]
    0x228013f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280144: mov    rdi,rbx
    0x2280147: pop    rbx
    0x2280148: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280150: push   rbx
    0x2280151: mov    rbx,rdi
    0x2280154: call   1e1eb10 <GameCore::Definition::Route_XP2::~Route_XP2()@plt>
    0x2280159: mov    rdi,rbx
    0x228015c: pop    rbx
    0x228015d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280120);
}

// XP2 pending 0x23018a0
void RouteXP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23018a0: mov    DWORD PTR [rdi+0x14],esi
    0x23018a3: ret
    */
    ::xp2::unimplemented(0x23018a0);
}

// XP2 pending 0x231e160
void RouteXP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e160: push   r14
    0x231e162: push   rbx
    0x231e163: push   rax
    0x231e164: mov    r14,rsi
    0x231e167: mov    rbx,rdi
    0x231e16a: call   1f55c00 <GameCore::Definition::Route_XP2::GetTypeName() const@plt>
    0x231e16f: mov    rdi,rbx
    0x231e172: mov    rsi,r14
    0x231e175: mov    rdx,rax
    0x231e178: add    rsp,0x8
    0x231e17c: pop    rbx
    0x231e17d: pop    r14
    0x231e17f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231e160);
}

// XP2 pending 0x231e190
const char * RouteXP2::GetTypeName() const {
    /* XP2 assembly
    0x231e190: add    rdi,0x20
    0x231e194: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231e190);
}

// XP2 pending 0x2320ad0
int32_t RouteXP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2320ad0: mov    eax,DWORD PTR [rdi+0x10]
    0x2320ad3: ret
    */
    ::xp2::unimplemented(0x2320ad0);
}

// XP2 pending 0x2320af0
void RouteXP2::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2320af0: mov    QWORD PTR [rdi+0x40],rsi
    0x2320af4: ret
    */
    ::xp2::unimplemented(0x2320af0);
}

// XP2 pending 0x2320b20
void RouteXP2::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320b20: mov    QWORD PTR [rdi+0x48],rsi
    0x2320b24: ret
    */
    ::xp2::unimplemented(0x2320b20);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2bcd8d0
void Routes::SetRoutePillaged(int iX, int iY, bool bPillaged) {
    /* XP2 assembly
    0x2bcd8d0: push   rbp
    0x2bcd8d1: push   r15
    0x2bcd8d3: push   r14
    0x2bcd8d5: push   rbx
    0x2bcd8d6: push   rax
    0x2bcd8d7: mov    r14d,ecx
    0x2bcd8da: mov    ebp,edx
    0x2bcd8dc: mov    ebx,esi
    0x2bcd8de: mov    r15,rdi
    0x2bcd8e1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2bcd8e6: mov    rcx,QWORD PTR [rax]
    0x2bcd8e9: mov    rdi,rax
    0x2bcd8ec: mov    esi,ebx
    0x2bcd8ee: mov    edx,ebp
    0x2bcd8f0: call   QWORD PTR [rcx+0x60]
    0x2bcd8f3: mov    rdi,r15
    0x2bcd8f6: mov    rsi,rax
    0x2bcd8f9: mov    edx,r14d
    0x2bcd8fc: add    rsp,0x8
    0x2bcd900: pop    rbx
    0x2bcd901: pop    r14
    0x2bcd903: pop    r15
    0x2bcd905: pop    rbp
    0x2bcd906: jmp    1ee9fc0 <GameCore::Map::Route::Builder::SetRoutePillaged(GameCore::Map::Plot::Instance*, bool)@plt>
    */
    ::xp2::unimplemented(0x2bcd8d0);
}

// XP2 pending 0x2bce230
bool Routes::RestoreVisualState() {
    /* XP2 assembly
    0x2bce230: push   rbp
    0x2bce231: push   r14
    0x2bce233: push   rbx
    0x2bce234: mov    r14,rdi
    0x2bce237: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2bce23c: mov    rbx,rax
    0x2bce23f: mov    rdi,rbx
    0x2bce242: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2bce247: test   eax,eax
    0x2bce249: jle    2bce277
    0x2bce24b: xor    ebp,ebp
    0x2bce24d: nop    DWORD PTR [rax]
    0x2bce250: mov    rax,QWORD PTR [rbx]
    0x2bce253: mov    rdi,rbx
    0x2bce256: mov    esi,ebp
    0x2bce258: call   QWORD PTR [rax+0x58]
    0x2bce25b: xor    edx,edx
    0x2bce25d: mov    rdi,r14
    0x2bce260: mov    rsi,rax
    0x2bce263: call   1ee59e0 <GameCore::Map::Route::Builder::RestoreVisualState(GameCore::Map::Plot::Instance const*, bool)@plt>
    0x2bce268: add    ebp,0x1
    0x2bce26b: mov    rdi,rbx
    0x2bce26e: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2bce273: cmp    ebp,eax
    0x2bce275: jl     2bce250
    0x2bce277: mov    al,0x1
    0x2bce279: pop    rbx
    0x2bce27a: pop    r14
    0x2bce27c: pop    rbp
    0x2bce27d: ret
    */
    ::xp2::unimplemented(0x2bce230);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2da6690
void PlantForest::Destruct() {
    /* XP2 assembly
    0x2da6690: push   rbx
    0x2da6691: mov    rbx,rdi
    0x2da6694: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da6699: mov    rdi,rbx
    0x2da669c: pop    rbx
    0x2da669d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2da6690);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2dc5260
void BuildImprovementAdjacent::Destruct() {
    /* XP2 assembly
    0x2dc5260: push   rbx
    0x2dc5261: mov    rbx,rdi
    0x2dc5264: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc5269: mov    rdi,rbx
    0x2dc526c: pop    rbx
    0x2dc526d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dc5260);
}

// XP2 pending 0x2dc3c50
std::string AdjacentParameters::toString() const {
    /* XP2 assembly
    0x2dc3c50: push   rbp
    0x2dc3c51: push   r14
    0x2dc3c53: push   rbx
    0x2dc3c54: sub    rsp,0x10
    0x2dc3c58: mov    rbx,rsi
    0x2dc3c5b: mov    r14,rdi
    0x2dc3c5e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dc3c63: mov    esi,0x80
    0x2dc3c68: mov    rdi,r14
    0x2dc3c6b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dc3c70: mov    ebp,DWORD PTR [rbx+0x14]
    0x2dc3c73: mov    edi,ebp
    0x2dc3c75: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2dc3c7a: mov    rcx,rax
    0x2dc3c7d: mov    eax,DWORD PTR [rbx+0x8]
    0x2dc3c80: mov    r8d,DWORD PTR [rbx+0xc]
    0x2dc3c84: mov    r9d,DWORD PTR [rbx+0x10]
    0x2dc3c88: mov    DWORD PTR [rsp],eax
    0x2dc3c8b: lea    rsi,[rip+0x1d6483]        # 2f9a115 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters>+0xd5>
    0x2dc3c92: xor    eax,eax
    0x2dc3c94: mov    rdi,r14
    0x2dc3c97: mov    edx,ebp
    0x2dc3c99: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dc3c9e: mov    rax,r14
    0x2dc3ca1: add    rsp,0x10
    0x2dc3ca5: pop    rbx
    0x2dc3ca6: pop    r14
    0x2dc3ca8: pop    rbp
    0x2dc3ca9: ret
    0x2dc3caa: mov    rbx,rax
    0x2dc3cad: mov    rdi,r14
    0x2dc3cb0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dc3cb5: mov    rdi,rbx
    0x2dc3cb8: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dc3c50);
}

// XP2 pending 0x2dc5240
void AdjacentParameters::Destruct() {
    /* XP2 assembly
    0x2dc5240: push   rbx
    0x2dc5241: mov    rbx,rdi
    0x2dc5244: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2dc5249: mov    rdi,rbx
    0x2dc524c: pop    rbx
    0x2dc524d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dc5240);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2dc5da0
void BuildRoute::Destruct() {
    /* XP2 assembly
    0x2dc5da0: push   rbx
    0x2dc5da1: mov    rbx,rdi
    0x2dc5da4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc5da9: mov    rdi,rbx
    0x2dc5dac: pop    rbx
    0x2dc5dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dc5da0);
}

} // namespace c6::builder

namespace c6::builder {

// XP2 pending 0x2dc7b40
void RemoveImprovement::Destruct() {
    /* XP2 assembly
    0x2dc7b40: push   rbx
    0x2dc7b41: mov    rbx,rdi
    0x2dc7b44: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc7b49: mov    rdi,rbx
    0x2dc7b4c: pop    rbx
    0x2dc7b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2dc7b40);
}

} // namespace c6::builder
