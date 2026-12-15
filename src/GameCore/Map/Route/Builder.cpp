#include "GameCore/City/Founding.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/References.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Builder {
namespace {
namespace ops = SkipTurn;
using UnitOperations::Registry;

bool valid(const auto& rows, Id index) {
    return static_cast<Hash>(index) < rows.size();
}

GameCore::Unit::Instance& actor(GameCore::Map::Improvement::Builder& world, const GameCore::Unit::Operations::Manager& manager) {
    auto& player = world.game.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("builder operation requires the live unit and queue");
    return unit;
}

void finish_moves(GameCore::Map::Improvement::Builder& world, const GameCore::Unit::Instance& unit) {
    auto& grants = world.game.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

void exhaust(GameCore::Map::Improvement::Builder& world, GameCore::Unit::Operations::Manager& manager, GameCore::Unit::Instance& unit) {
    manager.Send({static_cast<ops::EventType>(0xc1300ee7), 0, 0});
    world.game.DelayedDestroy(&unit);
}

Id forest(const GameCore::Map::Improvement::Builder& world) {
    const auto& rows = world.yields.defs.features;
    const auto it = std::ranges::find(rows, GameCore::Utilities::MakeHash("FEATURE_FOREST"),
                                      &GameCore::Definition::Feature::hash);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

GameCore::Player::Resources& account(GameCore::Map::Improvement::Builder& world, Id player) {
    auto* stock = world.players.at(player).stock;
    if (!stock) throw std::logic_error("route cost requires the builder's resource account");
    return *stock;
}

} // namespace

}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a3e290
bool Improvement_XP2::IsRemovable() const { return removable; }

// Linux XP2 RVA 0x2a3e000
bool Improvement_XP2::IsBuildOnAdjacentPlot() const { return adjacent_plot; }

// Linux XP2 RVA 0x2dc5190
bool Improvement_XP2::IsAllowImpassableMovement() const { return allow_impassable_movement; }

} // namespace GameCore::Definition

namespace Simulation::Builder {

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
bool Planting::CanUnitAddFeature(Id type, const Plot* p, const GameCore::Unit::Instance* unit, bool,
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

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da62c0
PlantForest::PlantForest(Simulation::Builder::Planting& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2da6250
std::unique_ptr<PlantForest> PlantForest::Create(Simulation::Builder::Planting& rules) {
    return std::make_unique<PlantForest>(rules);
}

// Linux XP2 RVA 0x2da6220
bool PlantForest::Register(Simulation::UnitOperations::Registry& registry, Simulation::Builder::Planting& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da6670
Simulation::Builder::Hash PlantForest::GetOperationHash() { return 0x2c5b585e; }

// Linux XP2 RVA 0x2da6290
Simulation::Builder::Id PlantForest::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da6650
Simulation::SkipTurn::Request PlantForest::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return Simulation::SkipTurn::Request{Simulation::SkipTurn::Operation{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da62f0
bool PlantForest::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                           std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    auto& world = rules.terrain.world.build;
    const auto& unit = Simulation::Builder::actor(world, manager);
    if (Simulation::Builder::GetBuildCharges(unit) <= 0 || unit.IsGreatPerson() || !manager.unit.CanMove()) return false;
    const auto* p = location ? world.yields.map.GetPlot(*location) : nullptr;
    if (!p) return false;
    const auto& plot = world.yields.plots.at(p->index);
    if (plot.GetDistrictType() != -1 ||
        (unit.owner != -1 && world.yields.GetVisibleResource(unit.owner, plot.resource) != -1) ||
        plot.improvement != -1 || plot.feature != -1 ||
        Simulation::Harvest::GetFormationClass(world.game.grants, unit) != 2) return false;
    const Simulation::Builder::Id type = Simulation::Builder::forest(world);
    return type != -1 && rules.CanUnitAddFeature(type, p, &unit, visible_only);
}

// Linux XP2 RVA 0x2da6420
void PlantForest::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& harvest = rules.terrain.world;
    auto& world = harvest.build;
    auto& unit = Simulation::Builder::actor(world, manager);
    world.ReportObserver(manager, unit);
    const auto* local = world.GetLocalPlayerVisibility();
    const bool visible = local && local->IsVisible(unit.operations.location);
    manager.Send({Simulation::SkipTurn::EventType::started, hash, 0});
    if (visible) manager.Send({Simulation::SkipTurn::EventType(0x981a9186), 0xeebd0d4c});
    const auto* p = world.yields.map.GetPlot(unit.operations.location);
    if (!p) throw std::invalid_argument("Plant Forest requires a placed unit");
    rules.SetFeatureHasBeenAdded(*p, true);
    if (harvest.terrain_report) harvest.terrain_report(0x878cd252, unit.operations.location, 0);
    const Simulation::Builder::Id type = Simulation::Builder::forest(world);
    if (type == -1) throw std::logic_error("missing FEATURE_FOREST");
    const auto* current = world.yields.map.GetPlot(unit.operations.location);
    if (!current) throw std::invalid_argument("Plant Forest requires a placed unit");
    rules.terrain.SetFeatureType(*current, type, -1);
    Simulation::Builder::ChangeBuildCharges(unit, -1, manager.effects);
    if (Simulation::Builder::GetBuildCharges(unit) > 0) Simulation::Builder::finish_moves(world, unit);
    else Simulation::Builder::exhaust(world, manager, unit);
    data.action = true;
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc79b0
RemoveImprovement::RemoveImprovement(GameCore::Map::Improvement::Builder& world) : GameCore::Unit::Operations::BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2dc7910
std::unique_ptr<RemoveImprovement> RemoveImprovement::Create(GameCore::Map::Improvement::Builder& world) {
    return std::make_unique<RemoveImprovement>(world);
}

// Linux XP2 RVA 0x2dc78e0
bool RemoveImprovement::Register(Simulation::UnitOperations::Registry& registry, GameCore::Map::Improvement::Builder& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc7b30
Simulation::Builder::Hash RemoveImprovement::GetOperationHash() { return 0xb1a33524; }

// Linux XP2 RVA 0x2dc7980
Simulation::Builder::Id RemoveImprovement::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Inherited request uses the same operation hash.
// Linux XP2 RVA 0x2daa070
Simulation::SkipTurn::Request RemoveImprovement::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return Simulation::SkipTurn::Request{Simulation::SkipTurn::Operation{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2dc79e0
bool RemoveImprovement::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation&,
                                 std::optional<Simulation::PlotCoord> location, bool) const {
    const auto* p = location ? world.yields.map.GetPlot(*location) : nullptr;
    if (!p) return false;
    const auto& unit = Simulation::Builder::actor(world, manager);
    if (Simulation::Builder::GetBuildCharges(unit) <= 0 || unit.IsGreatPerson() || !manager.unit.CanMove()) return false;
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
void RemoveImprovement::Start(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = Simulation::Builder::actor(world, manager);
    world.ReportObserver(manager, unit);
    const auto* p = world.yields.map.GetPlot(unit.operations.location);
    if (!p) throw std::invalid_argument("Remove Improvement requires a placed unit");
    const Simulation::Builder::Id old = world.yields.plots.at(p->index).improvement;
    if (old != -1) {
        manager.Send({Simulation::SkipTurn::EventType::started, hash, old});
        world.SetImprovementType(world.yields.map.GetPlot(unit.operations.location), -1, unit.owner, -1, false);
        Simulation::Builder::finish_moves(world, unit);
        data.action = true;
    }
    data.remove = true;
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Definition {

// Linux XP2 RVA 0x242d630
Simulation::Builder::Id Route::GetPlacementValue() const { return placement; }

// Linux XP2 RVA 0x2bcea40
bool Route::IsPlacementRequiresRoutePresent() const { return requires_route; }

// Linux XP2 RVA 0x2bcea50
bool Route::IsPlacementRequiresOwnedTile() const { return owned; }

// Linux XP2 RVA 0x2bceae0
bool Route_XP2::IsBuildOnlyWithUnit() const { return unit_only; }

// Linux XP2 RVA 0x2bce960
bool Route::IsSupportsBridges() const { return bridges; }

// Linux XP2 RVA 0x2dc5d40
Simulation::Builder::Id Route_XP2::GetBuildWithUnitChargeCost() const { return charges; }

// Linux XP2 RVA 0x2dc5d90
Simulation::Builder::Id Route_ResourceCost::GetBuildWithUnitCost() const { return cost; }

} // namespace GameCore::Definition

namespace GameCore::Map::Route {

// Linux XP2 RVA 0x2955df0
Simulation::Builder::Id Builder::GetTypeIndex(Simulation::Builder::Hash value) const {
    if (value < definitions.size()) return Simulation::Builder::Id(value);
    if (!Simulation::IsHash(value)) return -1;
    const auto it = std::ranges::find(definitions, value, &GameCore::Definition::Route::hash);
    return it == definitions.end() ? -1 : Simulation::Builder::Id(it - definitions.begin());
}

Simulation::Builder::Id Builder::GetIndex(Simulation::Builder::Hash value) const { return GetTypeIndex(value); }

// Linux XP2 RVA 0x2bcdb40
bool Builder::CanHaveRoute(Simulation::PlotCoord location, Simulation::Builder::Id type) const {
    return CanHaveRoute(map.build.yields.map.GetPlot(location), type);
}

// Linux XP2 RVA 0x2bcdb70
bool Builder::CanHaveRoute(const Simulation::Builder::Plot* p, Simulation::Builder::Id type) const {
    if (!p) return false;
    if (type == -1) return true;
    const auto& yields = map.build.yields;
    if (yields.plots.at(p->index).IsWater(yields.defs) || !Simulation::Builder::valid(definitions, type)) return false;
    const auto& row = definitions[type];
    const auto& route = map.routes.at(p->index);
    if (row.IsPlacementRequiresRoutePresent() && !route.IsRoute()) return false;
    const Simulation::Builder::Id old = route.GetRouteType();
    return !Simulation::Builder::valid(definitions, old) || definitions[old].GetPlacementValue() <= row.GetPlacementValue();
}

// Linux XP2 RVA 0x2bcdc10
Simulation::Builder::Id Builder::GetBestRouteToBuild(Simulation::PlotCoord location, Simulation::Builder::Id owner, Simulation::Builder::Id unit) const {
    return GetBestRouteToBuild(map.build.yields.map.GetPlot(location), owner, unit);
}

// Linux XP2 RVA 0x2bcdc40
Simulation::Builder::Id Builder::GetBestRouteToBuild(const Simulation::Builder::Plot* p, Simulation::Builder::Id owner, Simulation::Builder::Id unit) const {
    if (!p || owner == -1) return -1;
    const auto& grants = map.build.game.grants;
    const auto& game = grants.game;
    const Simulation::Builder::Id plot_owner = map.build.yields.plots.at(p->index).owner;
    Simulation::Builder::Id best = -1, value = -1;
    for (Simulation::Builder::Id i = 0; Simulation::Builder::valid(definitions, i); ++i) {
        const auto& row = definitions[i];
        if (row.GetPlacementValue() <= value || !CanHaveRoute(p, i) ||
            (row.IsPlacementRequiresOwnedTile() && plot_owner != owner)) continue;
        if (row.era != -1) {
            const Simulation::Builder::Id current = game.players.at(owner).era;
            if (current != row.era &&
                Simulation::GreatPeople::GetMaxEra(game.config.eras, current, row.era) == row.era) continue;
        }
        if ((unit == -1 && row.expansion && row.expansion->IsBuildOnlyWithUnit()) ||
            (row.tech != -1 && !grants.players.at(owner).techs.HasTech(grants.techs, row.tech))) continue;
        best = i;
        value = row.GetPlacementValue();
    }
    if (plot_owner == -1) return best;
    const auto* player = game.GetPlayer(plot_owner);
    const auto* trade = player ? player->GetTrade() : nullptr;
    const Simulation::Builder::Id level = trade ? trade->GetImprovedRouteLevel() : 0;
    if (value < 0 || level <= 0) return best;
    // The second scan uses exact placement equality and the last non-unit-only match.
    const Simulation::Builder::Id wanted = Simulation::Builder::Id(Simulation::Builder::Hash(value) + Simulation::Builder::Hash(level));
    for (Simulation::Builder::Id i = 0; Simulation::Builder::valid(definitions, i); ++i) {
        const auto& row = definitions[i];
        if ((!row.expansion || !row.expansion->IsBuildOnlyWithUnit()) && row.GetPlacementValue() == wanted) best = i;
    }
    return best;
}

// Linux XP2 RVA 0x2bcd420
void Builder::SetRouteType(Simulation::Builder::Id x, Simulation::Builder::Id y, Simulation::Builder::Id type, Simulation::Builder::Id player) {
    SetRouteType(map.build.yields.map.GetPlot(x, y), type, player);
}

// Linux XP2 RVA 0x2bcd5c0
void Builder::SetRouteType(Simulation::PlotCoord location, Simulation::Builder::Id type, Simulation::Builder::Id player) {
    SetRouteType(map.build.yields.map.GetPlot(location), type, player);
}

// Linux XP2 RVA 0x2bcd460
void Builder::SetRouteType(const Simulation::Builder::Plot* p, Simulation::Builder::Id type, Simulation::Builder::Id player) {
    if (!p) throw std::invalid_argument("route placement requires a plot");
    auto& route = map.routes.at(p->index);
    const Simulation::Builder::Id old = route.GetRouteType();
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
        if (!Simulation::Builder::valid(definitions, type)) return;
        const auto& row = definitions[type];
        Simulation::Builder::Id era = row.era;
        if (era == -1) {
            const auto& eras = map.build.game.grants.game.config.eras;
            const auto first = std::ranges::min_element(eras, {}, &Simulation::Initialization::Era::chronology);
            if (first != eras.end()) era = Simulation::Builder::Id(first - eras.begin());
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
bool Builder::RestoreVisibility(const Simulation::Builder::Plot& plot) const {
    const Simulation::Builder::Id type = map.routes.at(plot.index).GetRouteType();
    if (type == -1) return true;
    const auto& game = map.build.game.grants.game;
    const auto* sight = game.visibility;
    if (!sight || sight->AreVisibilityUpdateMessagesDisabled()) return true;
    if (sight->GetRevealedRouteType(game.local_observer, plot.index) == type && map.build.plot_report) {
        const auto state = sight->GetVisibility(game.local_observer).GetRevealedState(plot.index);
        map.build.plot_report(0x33d8725a, plot.location, static_cast<Simulation::Builder::Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2bce340
bool Builder::RestoreVisibility() const {
    const auto& grid = map.build.yields.map;
    for (Simulation::Builder::Hash i = 0; i < grid.GetPlotCount(); ++i)
        RestoreVisibility(*grid.GetPlotUnchecked(Simulation::Builder::Id(i)));
    return true;
}

// Linux XP2 RVA 0x2bce390
bool Builder::SwapVisibility(Simulation::Builder::Id previous) const {
    if (previous == -1) return RestoreVisibility();
    const auto& game = map.build.game.grants.game;
    const Simulation::Builder::Id observer = game.local_observer;
    const auto* sight = game.visibility;
    if (observer == previous || !sight) return true;
    const auto& current = sight->GetVisibility(observer);
    const auto& old = sight->GetVisibility(previous);
    const auto& grid = map.build.yields.map;
    for (Simulation::Builder::Hash i = 0; i < grid.GetPlotCount(); ++i) {
        const Simulation::Builder::Id type = map.routes.at(i).GetRouteType();
        if (type == -1) continue;
        const bool before = sight->GetRevealedRouteType(previous, i) == type;
        const auto old_state = old.GetRevealedState(i);
        const bool now = sight->GetRevealedRouteType(observer, i) == type;
        const auto state = current.GetRevealedState(i);
        if ((old_state != state || before != now) && map.build.plot_report)
            map.build.plot_report(0x33d8725a, grid.GetPlotXY(i), static_cast<Simulation::Builder::Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2bcd6c0
bool Builder::RestoreVisualState(const Simulation::Builder::Plot& p, bool all_directions) {
    const Simulation::Builder::Id type = map.routes.at(p.index).GetRouteType();
    if (type == -1) return true;
    auto& game = map.build.game.grants.game;
    const Simulation::Builder::Hash mask = all_directions ? 0x3f : 0x1c;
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
    for (Simulation::Builder::Id player : game.lists.alive) {
        if (sight->GetVisibility(player).IsVisible(p.location))
            sight->SetRevealedRouteType(player, p.index, type);
    }
    sight->SetRevealedRouteType(1000, p.index, type);
    const Simulation::Builder::Id local = game.local_observer;
    if (!sight->AreVisibilityUpdateMessagesDisabled() &&
        sight->GetRevealedRouteType(local, p.index) == type && map.build.plot_report) {
        const auto state = sight->GetVisibility(local).GetRevealedState(p.index);
        map.build.plot_report(0x33d8725a, p.location, static_cast<Simulation::Builder::Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2bcd940
GameCore::Map::Route::Connections Builder::CalculateRouteConnectivity(const Simulation::Builder::Plot* p, Simulation::Builder::Hash mask) const {
    GameCore::Map::Route::Connections bits;
    const auto& game = map.build.game.grants.game;
    const auto* geometry = game.map;
    if (!p || !geometry) return bits;

    // Snapshot all six directions before a neighbor report can change the map.
    std::array<Simulation::Builder::Id, 6> types{};
    for (Simulation::Builder::Id i = 0; i < 6; ++i) {
        const auto* q = geometry->GetAdjacentPlot(p->location, i);
        types[i] = q ? map.routes.at(q->index).GetRouteType() : -1;
    }
    for (Simulation::Builder::Id i = 0; i < 6; ++i) {
        if (types[i] == -1) continue;
        bool paired = false;
        for (Simulation::Builder::Id j = 0; j < 6; ++j) {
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
Simulation::Builder::Id Builder::GetBestRoutePossibleInGame() const {
    Simulation::Builder::Id best = -1, value = -1;
    for (Simulation::Builder::Id i = 0; Simulation::Builder::valid(definitions, i); ++i) {
        const Simulation::Builder::Id placement = definitions[i].GetPlacementValue();
        if (placement > value) {
            best = i;
            value = placement;
        }
    }
    return best;
}

// Linux XP2 RVA 0x2c066c0
void Builder::PlaceRoadAlongPath(const std::vector<Simulation::Builder::Id>& path, Simulation::Builder::Id player) {
    const auto* geometry = map.build.game.grants.game.map;
    if (path.empty() || !geometry) return;
    for (Simulation::Builder::Id index : path) {
        const auto* p = geometry->GetPlot(index);
        if (!p) continue;
        const Simulation::Builder::Id type = GetBestRouteToBuild(p, player, -1);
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
void Builder::PlaceRouteForPlayer(GameCore::Trade::Manager& trade, const GameCore::City::Trade* from,
                                 const GameCore::City::Trade* to, Simulation::Builder::Id player) {
    if (!from || !to || player == -1 || from->plot == to->plot ||
        !map.build.game.grants.game.game_attached) return;
    if (trade.HasExistingPath(from->key, to->key)) {
        if (const auto* path = trade.GetExistingPath(from->key, to->key))
            PlaceRoadAlongPath(*path, player);
        return;
    }
    Simulation::Trade::Path path;
    if (trade.FindNewPath(from->key, to->key, path)) {
        trade.graph.AddPathToCity(from->key, to->key, path);
        PlaceRoadAlongPath(path, player);
    }
}

// Linux XP2 RVA 0x2bce120
void Builder::UpgradePlayerRoutes(Simulation::Builder::Id player) {
    const auto* geometry = map.build.game.grants.game.map;
    if (!geometry) return;
    const Simulation::Builder::Id count = Simulation::Builder::Id(geometry->GetPlotCount());
    for (Simulation::Builder::Id index = 0; index < count; ++index) {
        const auto* p = geometry->GetPlot(index);
        if (!p || map.build.yields.plots.at(index).owner != player) continue;
        const auto& route = map.routes.at(index);
        if (!route.IsRoute()) continue;
        const Simulation::Builder::Id type = GetBestRouteToBuild(p, player, -1);
        if (type == -1 || !CanHaveRoute(p, type)) continue;
        const bool pillaged = route.IsRoutePillaged();
        if (route.GetRouteType() == type) continue;
        SetRouteType(p, type, player);
        if (pillaged) map.SetRoutePillaged(*p, true);
    }
}

// Linux XP2 RVA 0x2bce500
bool Builder::HasTwoCitiesConnectedByRoute(Simulation::PlotCoord start, Simulation::Builder::Id type, Simulation::Builder::Id player, CityPair& cities) const {
    cities.first.SetInvalid();
    cities.second.SetInvalid();
    const auto* geometry = map.build.game.grants.game.map;
    if (!geometry) return false;
    std::set<Simulation::Builder::Id> visited;
    FindTwoCitiesConnectedByRoute(start, type, player, cities, visited, geometry);
    return cities.first.IsValid() && cities.second.IsValid();
}

// Linux XP2 RVA 0x2bce5f0
bool Builder::FindTwoCitiesConnectedByRoute(Simulation::PlotCoord start, Simulation::Builder::Id type, Simulation::Builder::Id player, CityPair& cities,
                                           std::set<Simulation::Builder::Id>& visited, const GameCore::Map::IInstance* geometry) const {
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
    geometry->IterateNeighbors(p, 1, [&](const Simulation::Builder::Plot* neighbor) {
        VisitRouteNeighbor(neighbor, found, type, player, cities, visited, geometry);
    });
    return found;
}

// Linux XP2 RVA 0x2bce900
void Builder::VisitRouteNeighbor(const Simulation::Builder::Plot* p, bool& found, Simulation::Builder::Id type, Simulation::Builder::Id player, CityPair& cities,
                                std::set<Simulation::Builder::Id>& visited, const GameCore::Map::IInstance* geometry) const {
    if (p && !found)
        found = FindTwoCitiesConnectedByRoute(p->location, type, player, cities, visited, geometry);
}

} // namespace GameCore::Map::Route

namespace Simulation::Builder {

// Linux XP2 RVA 0x2d992d0
RouteParameters::RouteParameters(const GameCore::Map::Route::Builder& routes) : routes(routes) {}

// Linux XP2 RVA 0x2d98db0
bool RouteParameters::Read(const UnitOperations::Arguments& args) {
    const auto it = args.find(0x27394309);
    if (it != args.end()) route = routes.GetIndex(it->second);
    return true;
}

}

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5420
BuildRoute::BuildRoute(Routes& routes) : Simulation::Builder::Base::BuildRoute(routes) {}

// Linux XP2 RVA 0x2dc5380
std::unique_ptr<BuildRoute> BuildRoute::Create(Routes& routes) {
    return std::make_unique<BuildRoute>(routes);
}

// Linux XP2 RVA 0x2dc5350
bool BuildRoute::Register(Simulation::UnitOperations::Registry& registry, Routes& routes) {
    return registry.Register(Create(routes));
}

// Linux XP2 RVA 0x2dc5d30
Simulation::Builder::Hash BuildRoute::GetOperationHash() { return 0x06e68aef; }

// Linux XP2 RVA 0x2dc53f0
Simulation::Builder::Id BuildRoute::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc5c90
bool BuildRoute::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::SkipTurn::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    return true;
}

// Linux XP2 RVA 0x2dc5450
bool BuildRoute::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation&,
                          std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    auto& world = routes.map.build;
    const auto& unit = Simulation::Builder::actor(world, manager);
    if (!unit.operations.location.IsValid()) return false;
    const Simulation::Builder::Id type = routes.GetBestRouteToBuild(unit.operations.location, unit.owner, unit.type);
    if (!visible_only) {
        const auto* p = location ? world.yields.map.GetPlot(*location) : nullptr;
        if (type == -1 || !p || routes.map.routes.at(p->index).GetRouteType() == type ||
            !routes.CanHaveRoute(p, type)) return false;
    }
    for (auto [builder, route] : routes.builders) {
        if (!Simulation::Builder::valid(world.game.grants.types, builder) || !Simulation::Builder::valid(routes.definitions, route) ||
            builder != unit.type) continue;
        if (visible_only) return true;
        if (route != type) continue;
        const Simulation::Builder::Id charges = Simulation::Builder::GetBuildCharges(unit);
        const auto* expansion = routes.definitions[type].expansion;
        const Simulation::Builder::Id cost = expansion ? expansion->GetBuildWithUnitChargeCost() : 0;
        bool affordable = true;
        for (const auto& row : routes.costs) {
            if (row.route != type || !Simulation::Builder::valid(world.yields.defs.resources, row.resource)) continue;
            const auto amount = Simulation::Builder::account(world, unit.owner).GetResourceAmount(row.resource, Simulation::ResourceOwnership::Owned);
            if (amount < row.GetBuildWithUnitCost()) affordable = false;
        }
        return charges >= cost && affordable;
    }
    return false;
}

// Linux XP2 RVA 0x2dc58f0
void BuildRoute::Start(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData& data) const {
    auto& world = routes.map.build;
    auto& unit = Simulation::Builder::actor(world, manager);
    const Simulation::Builder::Id type = PlaceRoute(manager, unit, true);
    if (type != -1) {
        for (const auto& row : routes.costs) {
            if (row.route != type || !Simulation::Builder::valid(world.yields.defs.resources, row.resource)) continue;
            const Simulation::Builder::Id cost = row.GetBuildWithUnitCost();
            auto& stock = Simulation::Builder::account(world, unit.owner);
            if (stock.GetResourceAmount(row.resource, Simulation::ResourceOwnership::Owned) < cost) continue;
            stock.ChangeResourceAmount(row.resource, Simulation::ResourceOwnership::Owned, Simulation::Builder::Id(0u - Simulation::Builder::Hash(cost)),
                                       world.players.at(unit.owner).effects);
            routes.climate.ConsumeResource(unit.owner, row.resource, cost, 2,
                                          world.game.grants.game.IsMajor(unit.owner));
        }
        const auto* expansion = routes.definitions[type].expansion;
        const Simulation::Builder::Id charges = expansion ? expansion->GetBuildWithUnitChargeCost() : 0;
        SpendCharges(manager, unit, charges);
        data.action = true;
    }
    data.remove = true;
}

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::Builder {

// Linux XP2 RVA 0x2dc51a0
AdjacentParameters::AdjacentParameters(const GameCore::Map::Improvement::Builder& world) : definitions{world} {
    improvement = 0; // A subsequent Read with no improvement sets -1.
}

// Linux XP2 RVA 0x2dc3bf0
bool AdjacentParameters::Read(const UnitOperations::Arguments& args) {
    using namespace UnitOperations;
    const auto it = args.find(Key::improvement);
    improvement = it == args.end() ? -1 : definitions.GetIndex(it->second);
    GameCore::SharedParameters::SingleLocation::Read(args, Key::x, Key::y, target);
    return true;
}

}

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc3cc0
BuildImprovementAdjacent::BuildImprovementAdjacent(GameCore::Map::Improvement::Builder& world, GameCore::Map::Route::Builder* routes)
    : GameCore::Unit::Operations::BaseHandler(GetOperationHash()), world(world), routes(routes) {
    if (routes && &routes->map.build != &world)
        throw std::invalid_argument("adjacent construction and routes must share the map");
}

// Linux XP2 RVA 0x2dc3ae0
std::unique_ptr<BuildImprovementAdjacent> BuildImprovementAdjacent::Create(GameCore::Map::Improvement::Builder& world, GameCore::Map::Route::Builder* routes) {
    return std::make_unique<BuildImprovementAdjacent>(world, routes);
}

// Linux XP2 RVA 0x2dc3ab0
bool BuildImprovementAdjacent::Register(Simulation::UnitOperations::Registry& registry, GameCore::Map::Improvement::Builder& world, GameCore::Map::Route::Builder* routes) {
    return registry.Register(Create(world, routes));
}

// Linux XP2 RVA 0x2dc5180
Simulation::Builder::Hash BuildImprovementAdjacent::GetOperationHash() { return 0x38541ac6; }

// Linux XP2 RVA 0x2dc3b20
Simulation::Builder::Id BuildImprovementAdjacent::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc4c60
std::shared_ptr<Simulation::SkipTurn::Parameters> BuildImprovementAdjacent::MakeParameters() const {
    return std::make_shared<Simulation::Builder::AdjacentParameters>(world);
}

// Linux XP2 RVA 0x2dc4b70
bool BuildImprovementAdjacent::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::Builder::Id type, Simulation::PlotCoord target,
                                            Simulation::SkipTurn::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    out.parameters->target = target;
    out.parameters->improvement = type;
    return true;
}

// Linux XP2 RVA 0x2dc4690
Simulation::Builder::Id BuildImprovementAdjacent::GetImprovementReference(Simulation::Builder::Id value) const {
    return world.GetImprovementReference(value);
}

// Linux XP2 RVA 0x2dc4e50
void BuildImprovementAdjacent::CollectAdjacent(const GameCore::Unit::Instance& unit, const Simulation::Builder::Plot& source,
                                               const Simulation::Builder::Plot& target, Simulation::Builder::Id type, Simulation::PlotCoord filter,
                                               Simulation::Builder::AdjacentPreview& result) const {
    if (filter.IsValid() && filter != target.location) return;
    const auto& rules = world.yields;
    const auto append = [](std::vector<Simulation::Builder::Id>& rows, Simulation::Builder::Id id) {
        if (std::ranges::find(rows, id) == rows.end()) rows.push_back(id);
    };
    for (Simulation::Builder::Id i = 0; Simulation::Builder::valid(world.definitions, i); ++i) {
        if (type != -1 && type != i) continue;
        if (rules.plots.at(source.index).IsWater(rules.defs) !=
            rules.plots.at(target.index).IsWater(rules.defs)) continue;
        const auto& row = world.definitions[i];
        if (!world.Prerequisites(unit.owner, row.tech, row.civic) ||
            !std::ranges::any_of(row.units, [&](const Simulation::Builder::BuildUnit& b) { return world.MatchesUnit(b, unit.type); }) ||
            !row.IsBuildOnAdjacentPlot() || !world.CanBuildImprovement(i, unit.owner, unit.type, false) ||
            !world.CanHaveImprovement(target, i, unit.owner, false)) continue;
        append(result.improvements, i);
        append(result.plots, target.index);
    }
}

bool BuildImprovementAdjacent::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation& op,
                                         std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    return CanStart(manager, op, location, visible_only, nullptr);
}

// Linux XP2 RVA 0x2dc3cf0
bool BuildImprovementAdjacent::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation& op,
                                         std::optional<Simulation::PlotCoord> location, bool visible_only,
                                         Simulation::Builder::AdjacentPreview* result) const {
    const auto& unit = Simulation::Builder::actor(world, manager);
    if (Simulation::Builder::GetBuildCharges(unit) <= 0 || !manager.unit.CanMove()) return false;
    const auto& rules = world.yields;
    const auto& map = rules.map;
    const auto* source = location ? map.GetPlot(*location) : nullptr;
    if (!source) return false;
    if (world.HasFallout(source->index) &&
        !world.CanWorkFallout(rules.plots.at(source->index).owner, source->index)) return false;
    const Simulation::Builder::Id key = op.parameters ? op.parameters->improvement : -1;
    const Simulation::Builder::Id type = GetImprovementReference(key);
    const auto target = op.parameters ? op.parameters->target : Simulation::PlotCoord{-9999, -9999};
    if (visible_only && type != -1) return world.definitions.at(type).IsBuildOnAdjacentPlot();
    if (type == -1 || !target.IsValid()) {
        if (!result) return false;
        result->improvements.clear();
        result->plots.clear();
        map.IterateRing(source->location.x, source->location.y, 1, [&](const Simulation::Builder::Plot* p) {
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
            const Simulation::Builder::Id amount = rules.GetYieldFrom(key, change.yield, p, nullptr);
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
    const Simulation::Movement::Grid grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()};
    if (!grid.IsAdjacentPlotCoord(target, unit.operations.location)) return false;
    if (const auto* current = map.GetPlot(unit.operations.location)) {
        if (rules.plots.at(current->index).IsWater(rules.defs) != rules.plots.at(p->index).IsWater(rules.defs))
            return false;
    }
    // A fully specified target bypasses the XP2 adjacency flag used in the two preview paths.
    return std::ranges::any_of(row.units, [&](const Simulation::Builder::BuildUnit& b) { return world.MatchesUnit(b, unit.type); }) &&
           world.CanHaveImprovement(*p, type, unit.owner, false);
}

// Linux XP2 RVA 0x2dc4730
void BuildImprovementAdjacent::Start(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node& node,
                                     Simulation::SkipTurn::StartData& data) const {
    auto& unit = Simulation::Builder::actor(world, manager);
    world.ReportObserver(manager, unit);
    const Simulation::Builder::Id type = GetImprovementReference(node.parameters ? node.parameters->improvement : -1);
    if (type != -1) {
        const auto& row = world.definitions.at(type);
        if (row.IsAllowImpassableMovement() && !routes)
            throw std::logic_error("impassable improvement requires a route builder");
        const auto& map = world.yields.map;
        const Simulation::PlotCoord target = node.parameters->target;
        const Simulation::Builder::Id direction = map.GetDirectionToPlot(target, unit.operations.location);
        world.SetImprovementType(map.GetPlot(target), type, unit.owner, direction, false);
        if (row.IsAllowImpassableMovement()) {
            const Simulation::Builder::Id route = routes->GetBestRouteToBuild(target, unit.owner, unit.type);
            routes->SetRouteType(target, route, -1);
        }
        bool capture_owned;
        if (world.game.grants.players.at(unit.owner).culture.IsImprovementCultureBombTrigger(type, &capture_owned))
            world.culture_bomb(unit.operations.location, capture_owned);
        manager.Send({Simulation::SkipTurn::EventType::started, hash, type});
        world.ReportBuild(manager, unit);
        const auto* current = map.GetPlot(unit.operations.location);
        if (!current) throw std::invalid_argument("adjacent construction requires a placed unit");
        (void)world.yields.GetVisibleResource(unit.owner, world.yields.plots.at(current->index).resource);
        if (row.fortification > 0) {
            auto& grants = world.game.grants;
            for (auto occupant : grants.occupants.GetUnits(target)) {
                auto& other = grants.players.at(int(occupant.GetOwner())).units.at(occupant.GetID());
                Simulation::Fortify::SetFortifyTurns(other.operations, row.fortification);
                manager.effects.Send(other.owner, other.id, {static_cast<Simulation::SkipTurn::EventType>(0xf90fc0eb)});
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
        Simulation::Builder::ChangeBuildCharges(unit, -1, manager.effects);
        if (Simulation::Builder::GetBuildCharges(unit) > 0) Simulation::Builder::finish_moves(world, unit);
        else if (manager.unit.embarked || !Simulation::Fortify::IsCombat(manager.unit)) Simulation::Builder::exhaust(world, manager, unit);
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2dc5280
Simulation::Builder::AdjacentParameters* BuildImprovementAdjacent::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<Simulation::Builder::AdjacentParameters*>(parameters);
}

// Linux XP2 RVA 0x2dc5290
const Simulation::Builder::AdjacentParameters* BuildImprovementAdjacent::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const Simulation::Builder::AdjacentParameters*>(parameters);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216840
void Route::SetDescription(const char* value) {
    description = value ? value : "";
}

// Linux XP2 RVA 0x2216860
void Route::SetName(const char* value) {
    name = value ? value : "";
}

// Linux XP2 RVA 0x2216880
void Route::SetPrereqEra(const char* value) {
    if (value) prereq_era = value;
    else prereq_era.reset();
}

// Linux XP2 RVA 0x22168e0
void Route::SetRouteType(const char* value) {
    type = value ? value : "";
    hash = value ? GameCore::Utilities::MakeHash(type.c_str()) : 0;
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

// Linux XP2 RVA 0x226d1b0
void Route::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x226d1c0
void Route::SetMovementCost(float value) {
    movement_cost = value;
}

// Linux XP2 RVA 0x226d1d0
void Route::SetIsPlacementRequiresOwnedTile(bool value) {
    owned = value;
}

// Linux XP2 RVA 0x226d1e0
void Route::SetIsPlacementRequiresRoutePresent(bool value) {
    requires_route = value;
}

// Linux XP2 RVA 0x226d1f0
void Route::SetPlacementValue(std::int32_t value) {
    placement = value;
}

// Linux XP2 RVA 0x226d200
void Route::SetIsSupportsBridges(bool value) {
    bridges = value;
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

// Linux XP2 RVA 0x2300a70
void Route::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231e0a0
void Route::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x23205f0
std::int32_t Route::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x2320610
void Route::SetPrereqEraReference(const GameCore::Definition::Era * prereqEraReference) {
    prerequisite_era = prereqEraReference;
}

// Linux XP2 RVA 0x2320900
void Route::SetValidBuildUnits(GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    valid_build_units = std::move(validBuildUnits);
}

// Linux XP2 RVA 0x295bdd0
const char* Route::GetName() const {
    return name.c_str();
}

// Linux XP2 RVA 0x2216ae0
void Route_ResourceCost::SetResourceType(const char* value) {
    resource_type = value ? value : "";
}

// Linux XP2 RVA 0x2216b00
void Route_ResourceCost::SetRouteType(const char* value) {
    route_type = value ? value : "";
}

// XP2 pending 0x226d440
void Route_ResourceCost::Construct() {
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

// Linux XP2 RVA 0x226d4a0
void Route_ResourceCost::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x226d4b0
void Route_ResourceCost::SetBuildWithUnitCost(std::int32_t value) {
    cost = value;
}

// XP2 pending 0x2280080
// XP2 pending 0x22800b0
void Route_ResourceCost::Destruct() {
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

// Linux XP2 RVA 0x2301280
void Route_ResourceCost::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231e100
void Route_ResourceCost::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x23209b0
std::int32_t Route_ResourceCost::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x23209d0
void Route_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    resource_reference = resourceReference;
}

// Linux XP2 RVA 0x2320a50
void Route_ResourceCost::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    route_reference = routeReference;
}

// Linux XP2 RVA 0x2189e60
std::uint32_t Route_XP2::GetCollectionIndex() const {
    return collection_index;
}

// Linux XP2 RVA 0x2216d00
void Route_XP2::SetPrereqTech(const char* value) {
    if (value) prereq_tech = value;
    else prereq_tech.reset();
}

// Linux XP2 RVA 0x2216d60
void Route_XP2::SetRouteType(const char* value) {
    m_RouteType = value ? value : "";
    hash = value ? GameCore::Utilities::MakeHash(m_RouteType.c_str()) : 0;
}

// XP2 pending 0x226d930
void Route_XP2::Construct() {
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

// Linux XP2 RVA 0x226d990
void Route_XP2::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x226d9a0
void Route_XP2::SetIsBuildOnlyWithUnit(bool value) {
    unit_only = value;
}

// Linux XP2 RVA 0x226d9b0
void Route_XP2::SetBuildWithUnitChargeCost(std::int32_t value) {
    charges = value;
}

// XP2 pending 0x2280120
// XP2 pending 0x2280150
void Route_XP2::Destruct() {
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

// Linux XP2 RVA 0x23018a0
void Route_XP2::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231e160
void Route_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x231e190
const char* Route_XP2::GetTypeName() const {
    return m_RouteType.c_str();
}

// Linux XP2 RVA 0x2320ad0
std::int32_t Route_XP2::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x2320af0
void Route_XP2::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    prerequisite_tech = prereqTechReference;
}

// Linux XP2 RVA 0x2320b20
void Route_XP2::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    route_reference = routeReference;
}

} // namespace GameCore::Definition

namespace GameCore::Map::Route {

// Linux XP2 RVA 0x2bcd8d0
void Builder::SetRoutePillaged(int x, int y, bool pillaged) {
    if (const auto* plot = map.build.yields.map.GetPlot(x, y)) map.SetRoutePillaged(*plot, pillaged);
}

// XP2 pending 0x2bce230
bool Builder::RestoreVisualState() {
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

} // namespace GameCore::Map::Route

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6690
PlantForest::~PlantForest() = default;

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5260
BuildImprovementAdjacent::~BuildImprovementAdjacent() = default;

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::Builder {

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

} // namespace Simulation::Builder

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5da0
BuildRoute::~BuildRoute() = default;

// Linux XP2 RVA 0x2dc7b40
RemoveImprovement::~RemoveImprovement() = default;

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Definition {

// Linux XP2 RVA 0x261fb00
std::uint32_t Route::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x2300fa0
std::uint32_t Route::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x231e0d0
const char* Route::GetTypeName() const { return type.c_str(); }

// Linux XP2 RVA 0x2b98630
float Route::GetMovementCost() const { return movement_cost.value(); }

// Linux XP2 RVA 0x2bcead0
std::uint32_t Route::GetRouteTypeHash() const { return hash; }

// Linux XP2 RVA 0x2b98620
const GameCore::Definition::Era* Route::GetPrereqEraReference() const { return prerequisite_era; }

// Linux XP2 RVA 0x2301dd0
std::uint32_t Route_XP2::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x2189e50
const GameCore::Definition::Technology* Route_XP2::GetPrereqTechReference() const { return prerequisite_tech; }

// Linux XP2 RVA 0x2dc5d80
const GameCore::Definition::Resource* Route_ResourceCost::GetResourceReference() const { return resource_reference; }

// Linux XP2 RVA 0x2dc5d70
const Route* Route_ResourceCost::GetRouteReference() const { return route_reference; }

} // namespace GameCore::Definition

namespace Simulation::Builder::Base {

// Linux XP2 RVA 0x2da9d90
Id RemoveImprovement::GetOperationType(const SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daa090
Hash RemoveImprovement::GetOperationHash() { return 0xb1a33524; }

} // namespace Simulation::Builder::Base
