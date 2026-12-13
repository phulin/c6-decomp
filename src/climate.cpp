#include "c6/climate.hpp"
#include "c6/player_events.hpp"

#include "c6/blocking.hpp"
#include "c6/builder_operations.hpp"
#include "c6/starting_grants.hpp"
#include "c6/plot_views.hpp"
#include "c6/plot_yield.hpp"
#include "c6/stats.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/terrain.hpp"
#include "c6/trade.hpp"
#include "c6/weather.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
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

// Linux XP2 RVA 0x296ae80
const Manager* Manager::Get(const components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.climate_index));
}

// Linux XP2 RVA 0x296aea0
Manager* Manager::Edit(components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.climate_index));
}

// Linux XP2 RVA 0x296aec0
void Manager::RegisterComponent(components::Game& game, const char* name, components::Factory factory) {
    game.climate_index = game.RegisterComponent(name, factory);
    game.climate_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x296af40
std::unique_ptr<Manager> Manager::CreateComponent(components::Game& game, ResourceClimate& fuel) {
    auto manager = std::make_unique<Manager>(fuel);
    manager->game = &game;
    return manager;
}

// Linux XP2 RVA 0x296afb0
Manager::Manager(ResourceClimate& fuel, plot_yield::Rules* rules, std::span<movement::Plot> plots)
    : ClimateData{fuel}, archive_id(NotificationTarget{-1, 0x4f, 0}.GetBits()),
      map(rules), movement_plots(plots) {}

// Linux XP2 RVA 0x296b090
Manager::~Manager() = default;

// Linux XP2 RVA 0x296b0c0
void Manager::operator delete(Manager* manager, std::destroying_delete_t) noexcept {
    std::destroy_at(manager);
    ::operator delete(manager);
}

// Linux XP2 RVA 0x296b0e0
void Manager::Initialize(components::Game* parent, weather::Manager* component) {
    game = parent;
    weather = component;
    ClimateDataHandler{*this}.EditValues().Initialize(weather);
}

// Linux XP2 RVA 0x296b100
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x296b110
void Manager::Reset() {
    Initialize(game, weather);
}

// Linux XP2 RVA 0x29735b0
ClimateData& Manager::EditValues() {
    return ClimateDataHandler{*this}.EditValues();
}

// Linux XP2 RVA 0x2972150
void Manager::InitializeLists(Int turn) {
    ClimateDataHandler{*this}.EditValues().InitializeLists(weather, turn);
}

// Linux XP2 RVA 0x296c380
void Manager::SequesterCarbon(Int player, Int amount, bool major) {
    if (!major) return;
    auto& rows = EditValues().sequestered;
    auto row = std::ranges::find(rows, player, &Carbon::owner);
    if (row == rows.end()) rows.push_back({player, amount});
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

// Linux XP2 RVA 0x2dedc20
void Manager::InitializeCoastalLowlands(std::span<const BuildingDefinition> buildings) {
    for (Int i = 0; i < std::ssize(buildings); ++i)
        if (buildings[i].blocks_coastal_flooding) flood_protection_buildings.push_back(i);
}

// Linux XP2 RVA 0x2dede20
bool Manager::IsProtected(Int plot) const {
    const auto* row = GetCoastalLowLand(plot);
    return row && row->protected_from_flooding;
}

// Linux XP2 RVA 0x2dede40
void Manager::GetProtectedPlots(std::vector<Int>& out, WorkerCityID city, Int type) const {
    out.clear();
    if (!HasFloodProtection(city) || !map) return;
    for (const auto& row : lowlands) {
        if (type != -1 && type != row.type) continue;
        const auto& tile = map->plots.at(row.plot);
        if (WorkerCityID{tile.owner, tile.city_id} == city) out.push_back(row.plot);
    }
}

// Linux XP2 RVA 0x2dedf30
bool Manager::HasFloodProtection(WorkerCityID id, Int* building, Int* progress) const {
    const auto* city = effects.terrain ? effects.terrain->world.Find(id.owner, id.id) : nullptr;
    if (!city) return false;

    Int best = -1, amount = 0;
    for (Int type : flood_protection_buildings) {
        if (city->buildings.HasBuilding(type)) {
            if (building) *building = type;
            if (progress) *progress = 100;
            return true;
        }
        if (!city->queue.HasBuildingBeenPlaced(type)) continue;
        const Int current = city->queue.GetProgress({ProductionKind::building, type});
        if (best == -1 || current > amount) {
            best = type;
            amount = current;
        }
    }

    // Only the progress query accepts an unfinished building.
    if (!progress) return false;
    if (building) *building = best;
    *progress = amount;
    return best != -1;
}

// Linux XP2 RVA 0x2bd5360
void Manager::OnPlotCityOwnershipChanged(PlotCoord location, WorkerCityID current, WorkerCityID previous) {
    if (current.owner == -1 || current.id == UINT32_MAX || !effects.terrain || !map) return;
    const auto* city = effects.terrain->world.Find(current.owner, current.id);
    if (!city) return;
    const Int plot = map->map.GetPlotIndex(location);
    if (plot < 0) return;
    if (IsProtected(plot) && effects.report_coastal)
        effects.report_coastal(BuildingEvent::coastal_removed, previous, -1, location, location, 0);

    Int building = -1;
    if (IsSubmerged(plot) || !HasFloodProtectionAt(current, location, &building)) {
        SetProtected(plot, false);
        return;
    }
    SetFlooded(plot, false);
    SetProtected(plot, true);
    const auto site = map->map.GetPlotXY(city->buildings.GetBuildingLocation(building));
    if (effects.report_coastal)
        effects.report_coastal(BuildingEvent::coastal_started, current, building, site, location, 100);
}

// Linux XP2 RVA 0x2dee130
bool Manager::HasFloodProtectionAt(WorkerCityID id, PlotCoord location, Int* building, Int* progress) const {
    if (!map) return false;
    const auto* row = GetCoastalLowLand(map->map.GetPlotIndex(location));
    if (!row || row->submerged || !HasFloodProtection(id, building, progress)) return false;
    const auto* plot = map->map.GetPlot(location);
    if (!plot) return false;
    const auto& tile = map->plots.at(plot->index);
    return WorkerCityID{tile.owner, tile.city_id} == id;
}

// Linux XP2 RVA 0x295b870
Int CoastalLowlandTypeIndex(std::span<const CoastalLowland> definitions, Hash key) {
    if (key < definitions.size()) return Int(key);
    if (key <= 0x7ff) return -1;
    const auto row = std::ranges::find(definitions, key, &CoastalLowland::hash);
    return row == definitions.end() ? -1 : row->type;
}

// Linux XP2 RVA 0x2953ab0
Int Manager::GetCoastalLowlandIndex(Hash key) const {
    return CoastalLowlandTypeIndex(coastal_types, key);
}

// Linux XP2 RVA 0x2dee2b0
void Manager::AddCoastalLowland(Int plot, Hash key) {
    const Int type = GetCoastalLowlandIndex(key);
    LowlandChange change;
    if (type == -1) {
        const auto row = std::ranges::find(lowlands, plot, &Lowland::plot);
        if (row == lowlands.end()) return;
        lowlands.erase(row);
        change = LowlandChange::removed;
    } else if (auto* row = EditCoastalLowLand(plot)) {
        if (row->type == type) return;
        row->type = type;
        change = LowlandChange::updated;
    } else {
        Lowland fresh{type, plot};
        const auto* tile = map ? map->map.GetPlot(plot) : nullptr;
        if (tile) fresh.original_terrain = map->plots.at(plot).terrain;
        if (tile && effects.terrain) {
            auto& terrain = *effects.terrain;
            if (&terrain.world.build.yields != map)
                throw std::invalid_argument("coastal lowland and terrain must share the same map");
            auto& rivers = fresh.original_rivers;
            plot_views::Instance{terrain, *tile}.GetRiverInfo(&rivers);
            // The stored crossing count is incremented even for bits already set.
            for (Int edge = 3; edge < 6; ++edge) {
                const Int direction = (edge + 1) % 6;
                const auto* other = map->map.GetAdjacentPlot(tile->location, direction);
                if (!other) continue;
                const plot_views::Instance view{terrain, *other};
                rivers.edges[edge] = edge == 3 ? view.IsWOfRiver() :
                                     edge == 4 ? view.IsNWOfRiver() : view.IsNEOfRiver();
                if (!rivers.edges[edge]) continue;
                rivers.flow[edge] = std::int8_t(edge == 3 ? view.GetRiverEFlowDirection() :
                                      edge == 4 ? view.GetRiverSEFlowDirection() : view.GetRiverSWFlowDirection());
                rivers.crossings |= 1 << direction;
                rivers.count = std::int8_t(rivers.count + 1);
            }
        }
        lowlands.push_back(fresh);
        change = LowlandChange::added;
    }
    if (!resources.generating && effects.report_lowland) {
        if (!map) throw std::logic_error("lowland report requires map coordinates");
        effects.report_lowland(map->map.GetPlotXY(plot), type, change);
    }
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
        auto* trader = trade.players.at(unit.owner).FindUnit({unit.owner, unit.id});
        if (!trader) throw std::logic_error("missing trader component");
        if (trader->IsOnActiveRoute(&trade))
            trade.CancelRoute(trader->origin, trader->destination);
        else
            trade.RelocateTrader(trader, -1);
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

// Linux XP2 RVA 0x2df1630
BestPlotEntry::BestPlotEntry() : plot(-1), priority(0) {}

// Linux XP2 RVA 0x2df1850
BestPlotEntry* BestPlotEntry::UninitializedMove(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return std::uninitialized_move(first, last, out);
}

// Linux XP2 RVA 0x2df18c0
BestPlotEntry* BestPlotEntry::MoveBackward(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return MoveBackwardGeneric(first, last, out);
}

// Linux XP2 RVA 0x2df1aa0
BestPlotEntry* BestPlotEntry::MoveBackwardGeneric(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return MoveBackwardChooser(first, last, out);
}

// Linux XP2 RVA 0x2df1ab0
BestPlotEntry* BestPlotEntry::MoveBackwardChooser(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return MoveBackwardImpl(first, last, out);
}

// Linux XP2 RVA 0x2df1ac0
BestPlotEntry* BestPlotEntry::MoveBackwardImpl(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return std::move_backward(first, last, out);
}

// Linux XP2 RVA 0x2df1b80
BestPlotEntry* BestPlotEntry::Move(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return MoveGeneric(first, last, out);
}

// Linux XP2 RVA 0x2df1b90
BestPlotEntry* BestPlotEntry::MoveGeneric(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return MoveChooser(first, last, out);
}

// Linux XP2 RVA 0x2df1ba0
BestPlotEntry* BestPlotEntry::MoveChooser(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return MoveImpl(first, last, out);
}

// Linux XP2 RVA 0x2df1bb0
BestPlotEntry* BestPlotEntry::MoveImpl(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return std::move(first, last, out);
}

// Linux XP2 RVA 0x2deead0
void Manager::FloodCoast(Int type, Int event) {
    const auto* world = effects.terrain ? &effects.terrain->world : nullptr;
    const std::span<const Int> majors = world ? world->build.game.grants.game.GetAliveMajors()
                                             : std::span<const Int>{};
    std::vector<BestPlotEntry> best(majors.size());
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
            if (effects.has_flood_protection ? effects.has_flood_protection(city) : HasFloodProtection(city)) {
                protected_cities.insert(key);
                continue;
            }
        }
        FloodTile(row.plot);
        for (std::size_t i = 0; i < majors.size(); ++i) {
            auto& entry = best[i];
            if (entry.priority == 3) continue;
            const Int player = majors[i];
            const auto state = world->visibility.GetVisibility(player).GetRevealedState(row.plot);
            Hash priority = 0;
            if (state == visibility::State::revealed) priority = 1;
            if (state == visibility::State::visible && tile.owner == player) priority = 3;
            if (priority > entry.priority) {
                entry.priority = priority;
                entry.plot = row.plot;
            }
        }
    }
    for (const auto& [id, owner] : protected_cities) {
        if (const auto* roster = resources.roster; roster && roster->game_attached)
            roster->signals->coastal_flood_mitigated.Emit({owner, id}, type);
        if (effects.protected_city) effects.protected_city({owner, id}, type);
        if (effects.report_protected) effects.report_protected({owner, id});
    }
    for (std::size_t i = 0; i < majors.size(); ++i) {
        if (!best[i].priority) continue;
        const Int player = majors[i];
        auto location = map->map.GetPlotXY(best[i].plot);
        if (!world->visibility.GetVisibility(player).IsVisible(location)) location.SetInvalid();
        if (effects.flood_notification) effects.flood_notification(player, location, type, event);
        if (effects.report_flood) effects.report_flood(player);
    }
}

// Linux XP2 RVA 0x2def3f0
void Manager::SubmergeCoast(Int type, Int /*event*/) {
    for (const auto& row : lowlands) {
        if (row.type != type) continue;
        const auto& tile = map_tile(*this, row.plot);
        if (tile.IsCity(map->defs)) continue;
        if (tile.owner != -1) {
            const WorkerCityID city{tile.owner, tile.city_id};
            if (effects.has_flood_protection ? effects.has_flood_protection(city) : HasFloodProtection(city))
                continue;
        }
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
    if (const auto* roster = resources.roster; roster && roster->game_attached)
        roster->signals->random_event_sea_level.Emit(event.type);
    if (effects.sea_level_signal) effects.sea_level_signal(event.type);
    if (effects.report_event) effects.report_event(*row);
    return true;
}

} // namespace c6::climate

#if 0 // XP2 scaffold
// GameCore::Game::Climate::AtmosphereModel
// XP2 pending 0x2730dd0
c6::climate::AtmosphereModel::~AtmosphereModel() {
    throw "TODO: reconstruct 0x2730dd0";
}
// XP2 pending 0x2c87bc0
GameCore::FixedPoint c6::climate::AtmosphereModel::GetCurrentAverageTemperature() const {
    throw "TODO: reconstruct 0x2c87bc0";
}
// XP2 pending 0x2c87be0
int c6::climate::AtmosphereModel::GetTotalForestedTiles() const {
    throw "TODO: reconstruct 0x2c87be0";
}
// XP2 pending 0x2c87bf0
int c6::climate::AtmosphereModel::GetCumulativeDeforestationPoints() const {
    throw "TODO: reconstruct 0x2c87bf0";
}
// XP2 pending 0x2c87c00
GameCore::DeforestationTypes c6::climate::AtmosphereModel::GetDeforestationType() const {
    throw "TODO: reconstruct 0x2c87c00";
}
// XP2 pending 0x2c87c10
int c6::climate::AtmosphereModel::GetNextIceLossTurns() const {
    throw "TODO: reconstruct 0x2c87c10";
}
// XP2 pending 0x2c87c20
int c6::climate::AtmosphereModel::GetNextSeaLevelRiseTurns() const {
    throw "TODO: reconstruct 0x2c87c20";
}
// XP2 pending 0x2730ce0
c6::climate::AtmosphereModel::AtmosphereModel() {
    throw "TODO: reconstruct 0x2730ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ClimateDataHandler
// XP2 pending 0x2974280
c6::climate::ClimateDataHandler::~ClimateDataHandler() {
    throw "TODO: reconstruct 0x2974280";
}
// XP2 pending 0x29752b0
c6::climate::ClimateDataHandler::~ClimateDataHandler() {
    throw "TODO: reconstruct 0x29752b0";
}
// XP2 pending 0x2974190
c6::climate::ClimateDataHandler::ClimateDataHandler(FAutoArchive & kParentArchive) {
    throw "TODO: reconstruct 0x2974190";
}
// XP2 pending 0x296a9a0
GameCore::Game::Climate::Storm * c6::climate::ClimateDataHandler::EditStormByIndex(int iStormIndex) {
    throw "TODO: reconstruct 0x296a9a0";
}
// XP2 pending 0x296aa00
GameCore::Game::Climate::Storm * c6::climate::ClimateDataHandler::EditActiveStormByIndex(int iStormIndex) {
    throw "TODO: reconstruct 0x296aa00";
}
// XP2 pending 0x296aa60
GameCore::Game::Climate::Storm * c6::climate::ClimateDataHandler::EditStormByID(const GameCore::StormID kID) {
    throw "TODO: reconstruct 0x296aa60";
}
// XP2 pending 0x296ab80
GameCore::Game::Climate::Drought * c6::climate::ClimateDataHandler::EditDroughtByIndex(int iDroughtIndex) {
    throw "TODO: reconstruct 0x296ab80";
}
// XP2 pending 0x296abe0
GameCore::Game::Climate::Drought * c6::climate::ClimateDataHandler::EditActiveDroughtByIndex(int iDroughtIndex) {
    throw "TODO: reconstruct 0x296abe0";
}
// XP2 pending 0x296ac40
GameCore::Game::Climate::Drought * c6::climate::ClimateDataHandler::EditDroughtByID(const GameCore::DroughtID kID) {
    throw "TODO: reconstruct 0x296ac40";
}
// XP2 pending 0x296ad60
GameCore::Game::Climate::OneOff * c6::climate::ClimateDataHandler::EditOneOffByID(const GameCore::OneOffID kID) {
    throw "TODO: reconstruct 0x296ad60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ClimateDataModel
// XP2 pending 0x273a880
c6::climate::ClimateDataModel::~ClimateDataModel() {
    throw "TODO: reconstruct 0x273a880";
}
// XP2 pending 0x2730d30
c6::climate::ClimateDataModel::ClimateDataModel() {
    throw "TODO: reconstruct 0x2730d30";
}
// XP2 pending 0x2c87e20
int c6::climate::ClimateDataModel::GetClimateChangeFromTemperature() const {
    throw "TODO: reconstruct 0x2c87e20";
}
// XP2 pending 0x2975250
c6::climate::ClimateDataModel::ClimateDataModel(FAutoArchive & kParentArchive) {
    throw "TODO: reconstruct 0x2975250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::Manager
// XP2 pending 0x296b120
bool c6::climate::Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    throw "TODO: reconstruct 0x296b120";
}
// XP2 pending 0x29718e0
bool c6::climate::Manager::IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const {
    throw "TODO: reconstruct 0x29718e0";
}
// XP2 pending 0x29719e0
String::Basic c6::climate::Manager::GetDirectionString(GameCore::DirectionTypes eDirection) {
    throw "TODO: reconstruct 0x29719e0";
}
// XP2 pending 0x2967930
void c6::climate::Manager::PostUnserialize() {
    throw "TODO: reconstruct 0x2967930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ResourceModel
// XP2 pending 0x2730dc0
c6::climate::ResourceModel::~ResourceModel() {
    throw "TODO: reconstruct 0x2730dc0";
}
// XP2 pending 0x2c87c30
int c6::climate::ResourceModel::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    throw "TODO: reconstruct 0x2c87c30";
}
// XP2 pending 0x2cb7330
int c6::climate::ResourceModel::GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    throw "TODO: reconstruct 0x2cb7330";
}
// XP2 pending 0x2c87c50
int c6::climate::ResourceModel::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    throw "TODO: reconstruct 0x2c87c50";
}
// XP2 pending 0x2c87c60
int c6::climate::ResourceModel::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2c87c60";
}
// XP2 pending 0x2730cf0
c6::climate::ResourceModel::ResourceModel() {
    throw "TODO: reconstruct 0x2730cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::SeaLevelModel
// XP2 pending 0x2730de0
c6::climate::SeaLevelModel::~SeaLevelModel() {
    throw "TODO: reconstruct 0x2730de0";
}
// XP2 pending 0x2730cd0
c6::climate::SeaLevelModel::SeaLevelModel() {
    throw "TODO: reconstruct 0x2730cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::CoastalLowlandDataHandler
// XP2 pending 0x2df1f50
const c6::climate::Manager::HandlerParentType & c6::climate::Manager::GetParent() const {
    throw "TODO: reconstruct 0x2df1f50";
}
// XP2 pending 0x2df1f70
c6::climate::Manager::HandlerParentType & c6::climate::Manager::EditParent() {
    throw "TODO: reconstruct 0x2df1f70";
}
// XP2 pending 0x2df22f0
c6::climate::Manager::Manager(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive) {
    throw "TODO: reconstruct 0x2df22f0";
}
// XP2 pending 0x2defe80
void c6::climate::Manager::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    throw "TODO: reconstruct 0x2defe80";
}
// XP2 pending 0x2df2660
GameCore::Map::Terrain::CoastalLowlandList & c6::climate::Manager::EditList() {
    throw "TODO: reconstruct 0x2df2660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::CoastalLowlandDataModel
// XP2 pending 0x2817900
c6::climate::Manager::~Manager() {
    throw "TODO: reconstruct 0x2817900";
}
// XP2 pending 0x2dedbd0
c6::climate::Manager::Manager(c6::climate::Manager::ParentType * pkParent) {
    throw "TODO: reconstruct 0x2dedbd0";
}
// XP2 pending 0x2df1ec0
const c6::climate::Manager::ParentType & c6::climate::Manager::GetParent() const {
    throw "TODO: reconstruct 0x2df1ec0";
}
// XP2 pending 0x2df2700
const GameCore::Map::Terrain::CoastalLowlandList & c6::climate::Manager::GetList() const {
    throw "TODO: reconstruct 0x2df2700";
}
// XP2 pending 0x2dedcd0
c6::climate::Manager::Manager(c6::climate::Manager::ParentType * pkParent, FAutoArchive & kParentArchive) {
    throw "TODO: reconstruct 0x2dedcd0";
}
#endif // XP2 scaffold
