#include "c6/climate.hpp"

#include "c6/builder_operations.hpp"
#include "c6/plot_yield.hpp"
#include "c6/stats.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/terrain.hpp"
#include "c6/trade.hpp"
#include "c6/weather.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace c6::climate {
namespace {
using Wide = std::int64_t;

Int narrow(Wide value) {
    return static_cast<Int>(value);
}

Int truncate(float value) {
    return value >= -0x1p31f && value < 0x1p31f ? static_cast<Int>(value)
                                               : std::numeric_limits<Int>::min();
}

Wide emissions(Int amount, ClimateFuel fuel) {
    const Wide power = Wide{amount} * fuel.power;
    return power > 0 ? static_cast<Wide>(static_cast<std::uint64_t>(power) * fuel.co2_per_kwh) : 0;
}

Wide adjust_speed(Wide amount, Int speed) {
    if (speed <= 0) return amount;
    return static_cast<Wide>(static_cast<std::uint64_t>(amount / speed) * 100);
}

Int scale(Wide value, Int divisor) {
    return narrow(std::min<Wide>(value / divisor, std::numeric_limits<Int>::max()));
}

plot_yield::Plot& map_tile(Manager& climate, Int index) {
    if (!climate.map) throw std::logic_error("climate map effect requires a map");
    if (!climate.movement_plots.empty() && climate.movement_plots.size() != climate.map->plots.size())
        throw std::invalid_argument("climate movement and yield maps differ in size");
    return climate.map->plots.at(index);
}
} // namespace

// Linux XP2 RVA 0x2968950
void ClimateData::InitializeLists(weather::Manager* weather, Int turn) {
    if (weather) {
        weather->active_storms.clear();
        for (Int i = 0; i < std::ssize(weather->storms); ++i) {
            if (weather->storms[i].active) weather->active_storms.push_back(i);
        }
        weather->active_droughts.clear();
        for (Int i = 0; i < std::ssize(weather->droughts); ++i) {
            if (weather->droughts[i].active) weather->active_droughts.push_back(i);
        }
        weather->active_one_offs.clear();
        const auto next = narrow(Wide{turn} + 1);
        for (Int i = 0; i < std::ssize(weather->one_offs); ++i) {
            const auto& site = weather->one_offs[i];
            const auto* row = random_events::detail::find_event(weather->events, site.type);
            if (row && narrow(Wide{site.start_turn} + row->duration) > next)
                weather->active_one_offs.push_back(i);
        }
        // The yield manager holds a projection of these same drought records.
        if (auto* map = weather->events.climate.map) {
            auto& rows = map->climate.droughts;
            rows.clear();
            for (auto& site : weather->droughts) {
                site.yield_index = rows.size();
                rows.push_back(plot_yield::Drought{site.type, site.active, site.plots});
            }
        }
    }
    resources.co2_by_usage.fill(0);
}

// Linux XP2 RVA 0x29686e0
void ClimateData::Initialize(weather::Manager* weather) {
    resources.consumed.clear();
    sequestered.clear();
    last_sea_level_points = -1;
    last_severity = tiles_flooded = tiles_submerged = 0;
    forested_tiles = first_resource_turn = -1;
    cumulative_points = co2_modifier = 0;
    deforestation_type = next_ice_loss_turns = next_sea_level_turns = -1;
    halt_flood_fertility = halt_storm_fertility = false;
    fertility_removal_chance = 0;
    this_co2.fill(0);
    last_co2.fill(0);
    worst_last_co2 = average_last_co2 = 0;
    if (weather) {
        weather->storms.clear();
        weather->droughts.clear();
        weather->one_offs.clear();
    }
    // With no one-offs left the current game turn cannot affect the result.
    InitializeLists(weather, 0);
}

// Linux XP2 RVA 0x296b0e0
void Manager::Initialize(weather::Manager* component) {
    weather = component;
    ClimateDataHandler{*this}.EditValues().Initialize(weather);
}

// Linux XP2 RVA 0x296b110
void Manager::Reset() {
    Initialize(weather);
}

// Linux XP2 RVA 0x2972150
void Manager::InitializeLists(Int turn) {
    ClimateDataHandler{*this}.EditValues().InitializeLists(weather, turn);
}

// Linux XP2 RVA 0x296c380
void Manager::SequesterCarbon(Int player, Int amount, bool major) {
    if (!major) return;
    auto row = std::ranges::find(sequestered, player, &Carbon::owner);
    if (row == sequestered.end()) sequestered.push_back({player, amount});
    else row->amount = narrow(Wide{row->amount} + amount);
    if (!resources.generating && report_sequestered) report_sequestered(player, amount);
}

// Linux XP2 RVA 0x2969010
Int ClimateData::GetPlayerCarbonSequestered(Int player) const {
    const auto row = std::ranges::find(sequestered, player, &Carbon::owner);
    return row == sequestered.end() ? 0 : row->amount;
}

// Linux XP2 RVA 0x2968f90
Int ClimateData::GetPlayerResourceConsumption(Int player, Int resource, bool turn) const {
    for (const auto& row : resources.consumed) {
        if (row.owner == player && row.resource == resource)
            return (turn ? row.turn_weighted_q8 : row.weighted_q8) >> 8;
    }
    return 0;
}

// Linux XP2 RVA 0x2969060
Int ClimateData::GetPlayerRawResourceConsumption(Int player, Int resource, bool turn) const {
    for (const auto& row : resources.consumed) {
        if (row.owner == player && row.resource == resource)
            return (turn ? row.turn_amount_q8 : row.amount_q8) >> 8;
    }
    return 0;
}

// Linux XP2 RVA 0x29690e0
Int ClimateData::GetPlayerResourceCO2Footprint(Int player, Int resource, bool turn) const {
    const auto row = resources.definitions.find(resource);
    if (row == resources.definitions.end()) return 0;
    const auto amount = GetPlayerResourceConsumption(player, resource, turn);
    return scale(adjust_speed(emissions(amount, row->second), resources.speed_percent), 1000);
}

// Linux XP2 RVA 0x2968e30
Int ClimateData::GetPlayerCO2Footprint(Int player, bool turn) const {
    std::uint64_t total = 0;
    for (const auto& [resource, fuel] : resources.definitions) {
        total += emissions(GetPlayerResourceConsumption(player, resource, turn), fuel);
    }
    const Wide adjusted = adjust_speed(static_cast<Wide>(total), resources.speed_percent);
    return scale(static_cast<Wide>(static_cast<std::uint64_t>(adjusted) -
                                   GetPlayerCarbonSequestered(player)), 1000);
}

// Linux XP2 RVA 0x2939650
Int ClimateData::GetPlayerThisTurnCO2(Int player) const {
    return this_co2.at(player);
}

// Linux XP2 RVA 0x2939680
Int ClimateData::GetPlayerLastTurnCO2(Int player) const {
    return last_co2.at(player);
}

// Linux XP2 RVA 0x29396b0
Int ClimateData::GetLastTurnWorstCO2() const {
    return worst_last_co2;
}

// Linux XP2 RVA 0x29396d0
Int ClimateData::GetLastTurnAverageCO2() const {
    return average_last_co2;
}

// Linux XP2 RVA 0x2973ee0
Int ClimateData::GetCO2FootprintModifier() const {
    return co2_modifier;
}

// Linux XP2 RVA 0x2968c50
Int ClimateData::GetTotalCO2Footprint() const {
    Wide total = 0;
    for (const auto id : ever_alive_majors) total += GetPlayerCO2Footprint(id, false);
    const Int percent = narrow(100LL + GetCO2FootprintModifier());
    return scale(static_cast<Wide>(static_cast<std::uint64_t>(total) * percent), 100);
}

// Linux XP2 RVA 0x2968b90
float ClimateData::GetTemperatureChange() const {
    if (!co2_per_degree || *co2_per_degree < 1000) return 0;
    return static_cast<float>(GetTotalCO2Footprint()) / static_cast<float>(*co2_per_degree / 1000);
}

// Linux XP2 RVA 0x2968b60
Int ClimateData::GetClimateChangeFromTemperature() const {
    const float change = GetTemperatureChange();
    // FixedPointT<8>(float).AsInt() retains the low 24 bits of the floor.
    return narrow(Wide{truncate(std::floor(change + change))} * 256) >> 8;
}

// Linux XP2 RVA 0x2968b20
Int ClimateData::GetClimateChangeFromRealism() const {
    const auto row = realism_points.find(realism);
    return row == realism_points.end() ? 0 : row->second;
}

// Linux XP2 RVA 0x2968b00
Int ClimateData::GetClimateChangeLevel() const {
    return narrow(Wide{GetClimateChangeFromRealism()} + GetClimateChangeFromTemperature());
}

// Linux XP2 RVA 0x2974390
Int ClimateData::GetTotalForestedTiles() const {
    return forested_tiles;
}

// Linux XP2 RVA 0x296bc30
Int Manager::GetCurrentTurnDeforestationPoints() {
    if (forested_tiles <= 0) return 0;
    Wide net = 0;
    for (const auto id : ever_alive) {
        for (const auto* observer : alive_barbarians) {
            if (!observer) continue;
            net += observer->GetMetOtherPlayerPlotFeatureRemovedCount(id);
            net -= observer->GetMetOtherPlayerPlacedForestCount(id);
            break;
        }
    }
    const Int percent = narrow(net * 100) / forested_tiles;
    for (const auto& level : levels) {
        if (percent < level.max_percent) {
            deforestation_type = level.type;
            return level.points;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x296b470
void Manager::DoTurn(Int turn, std::span<const Int> alive_majors, Int setting) {
    realism = setting;
    worst_last_co2 = 0;
    Int total = 0;
    for (const auto player : alive_majors) {
        last_co2.at(player) = this_co2.at(player);
        this_co2[player] = GetPlayerCO2Footprint(player, false);
        const Int delta = narrow(Wide{this_co2[player]} - last_co2[player]);
        worst_last_co2 = std::max(worst_last_co2, delta);
        total = narrow(Wide{total} + delta);
    }
    average_last_co2 = total / std::max<Int>(1, static_cast<Int>(alive_majors.size()));

    if (GetTotalForestedTiles() == -1) {
        Int count = 0;
        if (map) {
            const auto& grid = map->map;
            const auto end = grid.GetPlotXY(static_cast<Int>(grid.GetPlotCount()) - 1);
            for (Int x = 0; x <= end.x; ++x) {
                for (Int y = 0; y <= end.y; ++y) {
                    const auto* plot = grid.GetPlot(x, y);
                    if (plot && removable_features.contains(map->plots.at(plot->index).feature)) ++count;
                }
            }
        }
        forested_tiles = count;
    }
    if (GetAtmosphereModel().GetTurnFirstResourceConsumed() == -1 && !resources.consumed.empty())
        first_resource_turn = narrow(Wide{turn} - 1);
    if (GetAtmosphereModel().GetTurnFirstResourceConsumed() < 0) return;

    cumulative_points = narrow(Wide{cumulative_points} + GetCurrentTurnDeforestationPoints());
    if (turn > first_resource_turn) {
        const float average = static_cast<float>(cumulative_points) / (turn - first_resource_turn);
        for (const auto& effect : deforestation_effects) {
            if (average < effect.max_average) {
                co2_modifier = effect.co2_percent;
                break;
            }
        }
    }
    const Int adjusted = narrow(Wide{total} * (100LL + GetCO2FootprintModifier()));
    if (adjusted < 100) return;

    Int ice_points = -1, coast_points = -1, previous_loss = -1;
    for (const auto& event : events) {
        if (event.effect_operator != sea_level) continue;
        const auto previous = GetClimateChangeForLastSeaLevelEvent();
        if (event.points == previous) previous_loss = event.ice_loss;
        if (event.points <= previous || event.points <= GetClimateChangeLevel()) continue;
        if (ice_points == -1 && event.ice_loss > 0 && event.ice_loss != previous_loss)
            ice_points = event.points;
        if (coast_points == -1) {
            for (const auto& row : coastal_types) {
                if (event.hash == row.flood_event || event.hash == row.submerge_event)
                    coast_points = event.points;
            }
        }
        if (ice_points != -1 && coast_points != -1) break;
    }
    if (!co2_per_degree) return;
    const auto forecast = [&](Int points) {
        const Int difference = narrow(Wide{points} - GetClimateChangeFromRealism());
        const float degrees = static_cast<float>(difference) * 0.5f - GetAtmosphereModel().GetTemperatureChange();
        const Int remaining = truncate(static_cast<float>(*co2_per_degree / 1000) * degrees);
        return narrow(Wide{remaining / (adjusted / 100)} + 1);
    };
    // No match (or no positive rate) leaves the previous estimate in place.
    if (ice_points != -1) next_ice_loss_turns = forecast(ice_points);
    if (coast_points != -1) next_sea_level_turns = forecast(coast_points);
}

// Linux XP2 RVA 0x2dd8170
void Manager::AddIce(Int plot, Int event) {
    ice.push_back({plot, event});
    if (event != -1 && map && map->map.GetPlot(plot)) volatile_features.insert(plot);
}

// Linux XP2 RVA 0x2dd82c0
Int Manager::GetIceLossEvent(Int plot) const {
    const auto row = std::ranges::find(ice, plot, &Ice::plot);
    return row == ice.end() ? -1 : row->event;
}

// Linux XP2 RVA 0x2dd81f0
void Manager::MeltIce(Int event) {
    for (const auto& row : ice) {
        if (row.event != event) continue;
        map_tile(*this, row.plot).feature = -1;
        if (!movement_plots.empty()) movement_plots[row.plot].feature_change.reset();
        if (effects.report_melt) effects.report_melt(row.plot);
    }
}

// Linux XP2 RVA 0x2dedd70
const Lowland* Manager::GetCoastalLowLand(Int plot) const {
    const auto row = std::ranges::find(lowlands, plot, &Lowland::plot);
    return row == lowlands.end() ? nullptr : &*row;
}

// Linux XP2 RVA 0x2dee610
Lowland* Manager::EditCoastalLowLand(Int plot) {
    const auto row = std::ranges::find(lowlands, plot, &Lowland::plot);
    return row == lowlands.end() ? nullptr : &*row;
}

// Linux XP2 RVA 0x2deddc0
Int Manager::GetCoastalLowlandType(Int plot) const {
    const auto* tile = GetCoastalLowLand(plot);
    return tile ? tile->type : -1;
}

// Linux XP2 RVA 0x2dedde0
bool Manager::IsFlooded(Int plot) const {
    const auto* tile = GetCoastalLowLand(plot);
    return tile && tile->flooded;
}

// Linux XP2 RVA 0x2dede00
bool Manager::IsSubmerged(Int plot) const {
    const auto* tile = GetCoastalLowLand(plot);
    return tile && tile->submerged;
}

// Linux XP2 RVA 0x2df3320
void ClimateDataHandler::ChangeTilesFlooded(Int delta) {
    values.tiles_flooded = narrow(Wide{values.tiles_flooded} + delta);
}

// Linux XP2 RVA 0x2df3350
void ClimateDataHandler::ChangeTilesSubmerged(Int delta) {
    values.tiles_submerged = narrow(Wide{values.tiles_submerged} + delta);
}

// Linux XP2 RVA 0x2dee660
void Manager::SetFlooded(Int plot, bool value) {
    auto* tile = EditCoastalLowLand(plot);
    if (!tile || tile->flooded == value) return;
    tile->flooded = value;
    if (!resources.generating && effects.report_change) effects.report_change(plot, false, value);
    ChangeTilesFlooded(value ? 1 : -1);
    if (effects.set_valid_domains) effects.set_valid_domains(plot);
}

// Linux XP2 RVA 0x2dee980
void Manager::SetProtected(Int plot, bool value) {
    auto* tile = EditCoastalLowLand(plot);
    if (!tile || tile->protected_from_flooding == value) return;
    tile->protected_from_flooding = value;
    if (!resources.generating && effects.report_protection) effects.report_protection(plot, value);
}

// Linux XP2 RVA 0x2dee7f0
void Manager::SetSubmerged(Int plot, bool value) {
    auto* tile = EditCoastalLowLand(plot);
    if (!tile || tile->submerged == value) return;
    tile->submerged = value;
    if (!resources.generating && effects.report_change) effects.report_change(plot, true, value);
    ChangeTilesSubmerged(value ? 1 : -1);
    if (effects.set_valid_domains) effects.set_valid_domains(plot);
}

// Linux XP2 RVA 0x2def300
void Manager::FloodTile(Int plot) {
    auto& tile = map_tile(*this, plot);
    SetFlooded(plot, true);
    if (tile.owner != -1) {
        if (tile.improvement != -1) {
            if (effects.pillage_improvement) effects.pillage_improvement(plot);
            else tile.pillaged = true;
        } else if (tile.GetDistrictType() != -1 && effects.pillage_district) {
            effects.pillage_district(plot);
        }
    }
    if (!movement_plots.empty()) {
        auto& route = movement_plots[plot].route;
        if (route) route->pillaged = true;
    }
}

namespace {
void displace(const MapEffects& effects, initialization::StartingGrants& grants,
              initialization::StartingUnit& unit) {
    const auto& type = grants.types.at(unit.type);
    if (teleport_operations::IsSpy(type)) {
        const auto mission = teleport_operations::GetOperation(unit.operations);
        if (mission != -1) {
            auto& actor = effects.operations(unit);
            actor.Clear();
            effects.abort_mission(mission, actor);
        }
    } else if (type.IsMakeTradeRoute()) {
        if (!effects.trade) throw std::logic_error("submerged trader requires live trade manager");
        auto& trade = *effects.trade;
        auto& traders = trade.players.at(unit.owner).units;
        const auto trader = std::ranges::find(traders, trade::UnitID{unit.owner, unit.id}, &trade::Unit::key);
        if (trader == traders.end()) throw std::logic_error("missing trader component");
        if (trader->IsOnActiveRoute(&trade))
            trade.CancelRoute(trader->origin, trader->destination);
        else
            trade.RelocateTrader(&*trader, -1);
    } else {
        auto& actor = effects.operations(unit);
        skip_turn::MoveExecution move(actor);
        PlotCoord target = initialization::invalid;
        const auto& formation = actor.formation->formation;
        if (formation.IsValidLocation(actor.moves->player.units, unit.operations.location,
                                      0x10, &target, INT32_MAX, {}, actor.moves->validate) == 2)
            move.SetFormation(target, 1, 0);
    }
}
} // namespace

// Linux XP2 RVA 0x2def840
void Manager::SubmergeTile(Int plot) {
    auto& tile = map_tile(*this, plot);
    auto* terrain = effects.terrain;
    auto* world = terrain ? &terrain->world : nullptr;
    if (world && &world->build.yields != map)
        throw std::invalid_argument("submergence and terrain must share the same map");
    const auto& p = *map->map.GetPlot(plot);
    if (effects.submerge_signal) effects.submerge_signal(plot, true);
    SetSubmerged(plot, true);
    SetFlooded(plot, false);
    if (tile.improvement != -1) {
        if (world) world->build.SetImprovementType(&p, -1, -1, -1, false);
        else if (effects.remove_improvement) effects.remove_improvement(plot);
        else {
            tile.improvement = -1;
            tile.pillaged = false;
        }
    } else if (tile.GetDistrictType() != -1) {
        if (world) {
            auto* city = world->Find(tile.owner, tile.city_id);
            auto* districts = city ? city->queue.effects.districts : nullptr;
            if (auto* district = districts ? districts->EditDistrictAt(p.location) : nullptr)
                world->remove_district(*city, *district);
        } else if (effects.remove_district) effects.remove_district(plot);
    }
    if (world && world->routes) world->routes->SetRouteType(&p, -1, -1);
    if (!movement_plots.empty()) movement_plots[plot].route.reset();
    if (world && world->remove_portals) world->remove_portals(p.location);
    else if (effects.remove_portals) effects.remove_portals(plot);
    for (Int layer = 0; layer < 4; ++layer) {
        if (!world) {
            if (effects.displace_units) effects.displace_units(plot, layer);
            continue;
        }
        auto& grants = world->build.game.grants;
        const auto occupants = grants.occupants.GetUnits(p.location, layer);
        const std::vector<initialization::Occupant> snapshot(occupants.begin(), occupants.end());
        for (auto key : snapshot) {
            auto& player = grants.players.at(key.owner);
            if (auto* unit = player.FindByID(key.id)) displace(effects, grants, *unit);
        }
    }
    if (terrain) {
        terrain->SetFeatureType(p, -1, -1);
        terrain->SetTerrainType(&p, 15);
    } else {
        tile.feature = -1;
        tile.terrain = 15;
    }
    if (!movement_plots.empty()) {
        auto& movement = movement_plots[plot];
        movement.feature_change.reset();
        movement.improvement_change.reset();
        movement.terrain = tile.terrain;
        movement.water = true;
    }
    const auto set_resource = [&](Int type, Int count) {
        if (world) world->SetResourceType(p, type, count);
        else tile.resource = static_cast<std::int16_t>(type);
        if (effects.resource_changed) effects.resource_changed(plot, type, count);
    };
    const Int resource = tile.resource;
    set_resource(-1, 0);
    if (resource != -1 && sea_resources.contains(resource)) set_resource(resource, 1);
    if (effects.submerge_signal) effects.submerge_signal(plot, false);
}

// Linux XP2 RVA 0x2deead0
void Manager::FloodCoast(Int type, Int /*event*/) {
    // ComponentID compares its packed bits, with the instance ID in the high word.
    std::set<std::pair<std::uint32_t, Int>> protected_cities;
    for (const auto& row : lowlands) {
        if (row.type != type) continue;
        const auto& tile = map_tile(*this, row.plot);
        if (tile.IsCity(map->defs)) continue;
        const WorkerCityID city{tile.owner, tile.city_id};
        if (city.owner != -1 && city.id != 0xffffffffu) {
            const auto key = std::pair{city.id, city.owner};
            if (protected_cities.contains(key)) continue;
            if (effects.has_flood_protection && effects.has_flood_protection(city)) {
                protected_cities.insert(key);
                continue;
            }
        }
        FloodTile(row.plot);
    }
    if (effects.protected_city) {
        for (const auto& [id, owner] : protected_cities) effects.protected_city({owner, id}, type);
    }
}

// Linux XP2 RVA 0x2def3f0
void Manager::SubmergeCoast(Int type, Int /*event*/) {
    for (const auto& row : lowlands) {
        if (row.type != type) continue;
        const auto& tile = map_tile(*this, row.plot);
        if (tile.IsCity(map->defs)) continue;
        if (tile.owner != -1 && effects.has_flood_protection &&
            effects.has_flood_protection({tile.owner, tile.city_id})) continue;
        SubmergeTile(row.plot);
    }
}

// Sea-level branch. The other operators are in weather::Manager::TriggerEvent.
// Linux XP2 RVA 0x296c600
bool Manager::TriggerEvent(const world::PossibleEvent& event) {
    const auto row = std::ranges::find(events, event.type, &Event::type);
    if (row == events.end() || row->effect_operator != sea_level) return false;
    terrain::Manager terrain{*this};
    for (const auto& coastal : coastal_types) {
        if (row->hash == coastal.flood_event) terrain.FloodCoast(coastal.type, event.type);
        if (row->hash == coastal.submerge_event) terrain.SubmergeCoast(coastal.type, event.type);
    }
    SetClimateChangeForLastSeaLevelEvent(row->points);
    SetSeverityForLastSeaLevelEvent(row->severity);
    halt_flood_fertility = row->halt_flood_fertility;
    halt_storm_fertility = row->halt_storm_fertility;
    fertility_removal_chance = row->fertility_removal_chance;
    MeltIce(row->type);
    if (effects.sea_level_signal) effects.sea_level_signal(event.type);
    if (effects.report_event) effects.report_event(*row);
    return true;
}

} // namespace c6::climate
