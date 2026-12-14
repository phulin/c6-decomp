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
#include "c6/map_instance.hpp"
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

// Linux XP2 RVA 0x2967940
ClimateData::ClimateData(ResourceClimate& fuel) : resources(fuel) {}

// Linux XP2 RVA 0x2730df0
ClimateData::~ClimateData() = default;

// Linux XP2 RVA 0x2974190
ClimateDataHandler::ClimateDataHandler(ResourceClimate& fuel) : ClimateData(fuel) {}

// Linux XP2 RVA 0x296aa60
weather::Storm* ClimateDataHandler::EditStormByID(Int id) {
    return static_cast<Hash>(id) < storms.size() ? &storms[id] : nullptr;
}

// Linux XP2 RVA 0x296ac40
weather::Drought* ClimateDataHandler::EditDroughtByID(Int id) {
    return static_cast<Hash>(id) < droughts.size() ? &droughts[id] : nullptr;
}

// Linux XP2 RVA 0x296ad60
weather::OneOff* ClimateDataHandler::EditOneOffByID(Int id) {
    return static_cast<Hash>(id) < one_offs.size() ? &one_offs[id] : nullptr;
}

// Linux XP2 RVA 0x2968950
void ClimateData::InitializeLists(weather::Manager* weather, Int turn) {
    active_storms.clear();
    for (Int i = 0; i < std::ssize(storms); ++i) {
        if (storms[i].active) active_storms.push_back(i);
    }
    active_droughts.clear();
    for (Int i = 0; i < std::ssize(droughts); ++i) {
        if (droughts[i].active) active_droughts.push_back(i);
    }
    active_one_offs.clear();
    const auto next = narrow(Wide{turn} + 1);
    for (Int i = 0; i < std::ssize(one_offs); ++i) {
        const auto& site = one_offs[i];
        const auto* row = weather ? random_events::detail::find_event(weather->events, site.type) : nullptr;
        if (row && narrow(Wide{site.start_turn} + row->duration) > next)
            active_one_offs.push_back(i);
    }
    // The yield manager holds a projection of these same drought records.
    if (auto* map = weather ? weather->events.climate.map : nullptr) {
        auto& rows = map->climate.droughts;
        rows.clear();
        for (auto& site : droughts) {
            site.yield_index = rows.size();
            rows.push_back(plot_yield::Drought{site.type, site.active, site.plots});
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
    storms.clear();
    droughts.clear();
    one_offs.clear();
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
    : ClimateDataHandler{fuel}, CoastalLowlandDataHandler(rules, {}), archive_id(NotificationTarget{-1, 0x4f, 0}.GetBits()),
      movement_plots(plots) {}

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
    ClimateDataHandler::EditValues().Initialize(weather);
}

// Linux XP2 RVA 0x296b100
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x296b110
void Manager::Reset() {
    Initialize(game, weather);
}

// Linux XP2 RVA 0x29735b0
ClimateData& Manager::EditValues() {
    return ClimateDataHandler::EditValues();
}

// Linux XP2 RVA 0x2972150
void Manager::InitializeLists(Int turn) {
    ClimateDataHandler::EditValues().InitializeLists(weather, turn);
}

// Linux XP2 RVA 0x2967930
void Manager::PostUnserialize(Int turn) { InitializeLists(turn); }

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
    tiles_flooded = narrow(Wide{tiles_flooded} + delta);
}

// Linux XP2 RVA 0x2df3350
void ClimateDataHandler::ChangeTilesSubmerged(Int delta) {
    tiles_submerged = narrow(Wide{tiles_submerged} + delta);
}

// Linux XP2 RVA 0x2dedcd0
CoastalLowlandDataModel::CoastalLowlandDataModel(plot_yield::Rules* parent,
                                               std::span<const BuildingDefinition> definitions)
    : map(parent) {
    InitializeCoastalLowlands(definitions);
}

// Linux XP2 RVA 0x2df1ec0
const plot_yield::Rules* CoastalLowlandDataModel::GetParent() const { return map; }
// Linux XP2 RVA 0x2df1f50
const plot_yield::Rules* CoastalLowlandDataHandler::GetParent() const { return map; }
// Linux XP2 RVA 0x2df1f70
plot_yield::Rules* CoastalLowlandDataHandler::EditParent() { return map; }
// Linux XP2 RVA 0x2df2660
std::vector<Lowland>& CoastalLowlandDataHandler::EditList() { return lowlands; }
// Linux XP2 RVA 0x2df2700
const std::vector<Lowland>& CoastalLowlandDataModel::GetList() const { return lowlands; }

// Linux XP2 RVA 0x2dedc20
void CoastalLowlandDataModel::InitializeCoastalLowlands(std::span<const BuildingDefinition> buildings) {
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
    for (const auto& row : GetList()) {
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
        EditList().push_back(fresh);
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
    const auto* roster = world ? &world->build.game.grants.game : resources.roster;
    if (roster) roster->signals->plot_submerged_state_changed.Emit(p.location, true);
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
    terrain::Manager local{*this};
    auto* game = effects.terrain ? &effects.terrain->world.build.game.grants.game : nullptr;
    auto& terrain = game && game->GetMap() && game->GetMap()->terrain_manager
        ? terrain::Manager::Edit(*game) : local;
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
    /* XP2 assembly
    0x2730dd0: ret
    */
    throw "TODO: reconstruct 0x2730dd0";
}
// XP2 pending 0x2c87bc0
GameCore::FixedPoint c6::climate::AtmosphereModel::GetCurrentAverageTemperature() const {
    /* XP2 assembly
    0x2c87bc0: push   rbx
    0x2c87bc1: mov    rbx,rdi
    0x2c87bc4: mov    rax,QWORD PTR [rsi]
    0x2c87bc7: add    rsi,QWORD PTR [rax-0x18]
    0x2c87bcb: call   1e6b6e0 <GameCore::Game::Climate::ClimateData::GetCurrentAverageTemperature() const@plt>
    0x2c87bd0: mov    rax,rbx
    0x2c87bd3: pop    rbx
    0x2c87bd4: ret
    */
    throw "TODO: reconstruct 0x2c87bc0";
}
// XP2 pending 0x2c87be0
int c6::climate::AtmosphereModel::GetTotalForestedTiles() const {
    /* XP2 assembly
    0x2c87be0: mov    rax,QWORD PTR [rdi]
    0x2c87be3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87be7: jmp    1eaa130 <GameCore::Game::Climate::ClimateData::GetTotalForestedTiles() const@plt>
    */
    throw "TODO: reconstruct 0x2c87be0";
}
// XP2 pending 0x2c87bf0
int c6::climate::AtmosphereModel::GetCumulativeDeforestationPoints() const {
    /* XP2 assembly
    0x2c87bf0: mov    rax,QWORD PTR [rdi]
    0x2c87bf3: add    rdi,QWORD PTR [rax-0x18]
    0x2c87bf7: jmp    1e209f0 <GameCore::Game::Climate::ClimateData::GetCumulativeDeforestationPoints() const@plt>
    */
    throw "TODO: reconstruct 0x2c87bf0";
}
// XP2 pending 0x2c87c00
GameCore::DeforestationTypes c6::climate::AtmosphereModel::GetDeforestationType() const {
    /* XP2 assembly
    0x2c87c00: mov    rax,QWORD PTR [rdi]
    0x2c87c03: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c07: jmp    1f783f0 <GameCore::Game::Climate::ClimateData::GetDeforestationType() const@plt>
    */
    throw "TODO: reconstruct 0x2c87c00";
}
// XP2 pending 0x2c87c10
int c6::climate::AtmosphereModel::GetNextIceLossTurns() const {
    /* XP2 assembly
    0x2c87c10: mov    rax,QWORD PTR [rdi]
    0x2c87c13: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c17: jmp    1f44760 <GameCore::Game::Climate::ClimateData::GetNextIceLossTurns() const@plt>
    */
    throw "TODO: reconstruct 0x2c87c10";
}
// XP2 pending 0x2c87c20
int c6::climate::AtmosphereModel::GetNextSeaLevelRiseTurns() const {
    /* XP2 assembly
    0x2c87c20: mov    rax,QWORD PTR [rdi]
    0x2c87c23: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c27: jmp    1ea6880 <GameCore::Game::Climate::ClimateData::GetNextSeaLevelRiseTurns() const@plt>
    */
    throw "TODO: reconstruct 0x2c87c20";
}
// XP2 pending 0x2730ce0
c6::climate::AtmosphereModel::AtmosphereModel() {
    /* XP2 assembly
    0x2730ce0: mov    rax,QWORD PTR [rsi]
    0x2730ce3: mov    QWORD PTR [rdi],rax
    0x2730ce6: ret
    */
    throw "TODO: reconstruct 0x2730ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ClimateDataHandler
// XP2 pending 0x2974280
c6::climate::ClimateDataHandler::~ClimateDataHandler() {
    /* XP2 assembly
    0x2974280: push   r14
    0x2974282: push   rbx
    0x2974283: push   rax
    0x2974284: mov    r14,rdi
    0x2974287: mov    rbx,QWORD PTR [rip+0x1192cda]        # 3b06f68 <VTT for GameCore::Game::Climate::ClimateDataHandler+0x3e908>
    0x297428e: mov    rsi,rbx
    0x2974291: call   1f8ba80 <GameCore::Game::Climate::ClimateDataHandler::~ClimateDataHandler()@plt>
    0x2974296: lea    rdi,[r14+0x3a0]
    0x297429d: lea    rsi,[rbx+0x98]
    0x29742a4: call   1f81bf0 <GameCore::Game::Climate::OneOffModel::~OneOffModel()@plt>
    0x29742a9: lea    rdi,[r14+0x398]
    0x29742b0: lea    rsi,[rbx+0x90]
    0x29742b7: call   1f98e50 <GameCore::Game::Climate::DroughtModel::~DroughtModel()@plt>
    0x29742bc: lea    rdi,[r14+0x390]
    0x29742c3: lea    rsi,[rbx+0x88]
    0x29742ca: call   1f37a80 <GameCore::Game::Climate::StormModel::~StormModel()@plt>
    0x29742cf: lea    rdi,[r14+0x388]
    0x29742d6: mov    rsi,rbx
    0x29742d9: sub    rsi,0xffffffffffffff80
    0x29742dd: call   1ea1310 <GameCore::Game::Climate::ResourceModel::~ResourceModel()@plt>
    0x29742e2: lea    rdi,[r14+0x380]
    0x29742e9: lea    rsi,[rbx+0x78]
    0x29742ed: call   1f3dbe0 <GameCore::Game::Climate::AtmosphereModel::~AtmosphereModel()@plt>
    0x29742f2: add    rbx,0x70
    0x29742f6: mov    rdi,r14
    0x29742f9: mov    rsi,rbx
    0x29742fc: call   1f1dfe0 <GameCore::Game::Climate::SeaLevelModel::~SeaLevelModel()@plt>
    0x2974301: add    r14,0x8
    0x2974305: mov    rdi,r14
    0x2974308: add    rsp,0x8
    0x297430c: pop    rbx
    0x297430d: pop    r14
    0x297430f: jmp    1eb2830 <GameCore::Game::Climate::ClimateData::~ClimateData()@plt>
    */
    throw "TODO: reconstruct 0x2974280";
}
// XP2 pending 0x29752b0
c6::climate::ClimateDataHandler::~ClimateDataHandler() {
    /* XP2 assembly
    0x29752b0: add    rsi,0x8
    0x29752b4: jmp    1f73590 <GameCore::Game::Climate::ClimateDataModel::~ClimateDataModel()@plt>
    */
    throw "TODO: reconstruct 0x29752b0";
}
// XP2 pending 0x296a9a0
GameCore::Game::Climate::Storm * c6::climate::ClimateDataHandler::EditStormByIndex(int iStormIndex) {
    /* XP2 assembly
    0x296a9a0: push   rbp
    0x296a9a1: push   rbx
    0x296a9a2: push   rax
    0x296a9a3: mov    ebp,esi
    0x296a9a5: mov    rbx,rdi
    0x296a9a8: test   ebp,ebp
    0x296a9aa: js     296a9ea
    0x296a9ac: mov    rax,QWORD PTR [rbx]
    0x296a9af: mov    rax,QWORD PTR [rax-0x18]
    0x296a9b3: lea    rdi,[rbx+rax*1]
    0x296a9b7: add    rdi,0x280
    0x296a9be: call   1e5f5b0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::size() const@plt>
    0x296a9c3: cmp    eax,ebp
    0x296a9c5: jle    296a9ea
    0x296a9c7: mov    rax,QWORD PTR [rbx]
    0x296a9ca: mov    rax,QWORD PTR [rax-0x18]
    0x296a9ce: lea    rdi,[rbx+rax*1]
    0x296a9d2: add    rdi,0x270
    0x296a9d9: call   1fae0f0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x296a9de: mov    rdi,rax
    0x296a9e1: mov    esi,ebp
    0x296a9e3: call   1e1ceb0 <eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>::operator[](unsigned int)@plt>
    0x296a9e8: jmp    296a9ec
    0x296a9ea: xor    eax,eax
    0x296a9ec: add    rsp,0x8
    0x296a9f0: pop    rbx
    0x296a9f1: pop    rbp
    0x296a9f2: ret
    */
    throw "TODO: reconstruct 0x296a9a0";
}
// XP2 pending 0x296aa00
GameCore::Game::Climate::Storm * c6::climate::ClimateDataHandler::EditActiveStormByIndex(int iStormIndex) {
    /* XP2 assembly
    0x296aa00: push   rbp
    0x296aa01: push   rbx
    0x296aa02: push   rax
    0x296aa03: mov    ebp,esi
    0x296aa05: mov    rbx,rdi
    0x296aa08: mov    rax,QWORD PTR [rbx]
    0x296aa0b: mov    rax,QWORD PTR [rax-0x18]
    0x296aa0f: lea    rdi,[rbx+rax*1]
    0x296aa13: add    rdi,0x2a0
    0x296aa1a: call   1fb79b0 <eastl::vector<GameCore::StormID, eastl::allocator>::size() const@plt>
    0x296aa1f: cmp    eax,ebp
    0x296aa21: jbe    296aa57
    0x296aa23: mov    rax,QWORD PTR [rbx]
    0x296aa26: mov    rax,QWORD PTR [rax-0x18]
    0x296aa2a: lea    rdi,[rbx+rax*1]
    0x296aa2e: add    rdi,0x2a0
    0x296aa35: mov    esi,ebp
    0x296aa37: call   1f81980 <eastl::vector<GameCore::StormID, eastl::allocator>::operator[](unsigned int)@plt>
    0x296aa3c: mov    rbp,rsp
    0x296aa3f: mov    rdi,rbp
    0x296aa42: mov    rsi,rax
    0x296aa45: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x296aa4a: mov    rdi,rbx
    0x296aa4d: mov    rsi,rbp
    0x296aa50: call   1e5dac0 <GameCore::Game::Climate::ClimateDataHandler::EditStormByID(GameCore::StormID)@plt>
    0x296aa55: jmp    296aa59
    0x296aa57: xor    eax,eax
    0x296aa59: add    rsp,0x8
    0x296aa5d: pop    rbx
    0x296aa5e: pop    rbp
    0x296aa5f: ret
    */
    throw "TODO: reconstruct 0x296aa00";
}
// XP2 pending 0x296ab80
GameCore::Game::Climate::Drought * c6::climate::ClimateDataHandler::EditDroughtByIndex(int iDroughtIndex) {
    /* XP2 assembly
    0x296ab80: push   rbp
    0x296ab81: push   rbx
    0x296ab82: push   rax
    0x296ab83: mov    ebp,esi
    0x296ab85: mov    rbx,rdi
    0x296ab88: test   ebp,ebp
    0x296ab8a: js     296abca
    0x296ab8c: mov    rax,QWORD PTR [rbx]
    0x296ab8f: mov    rax,QWORD PTR [rax-0x18]
    0x296ab93: lea    rdi,[rbx+rax*1]
    0x296ab97: add    rdi,0x2d0
    0x296ab9e: call   1eefe40 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::size() const@plt>
    0x296aba3: cmp    eax,ebp
    0x296aba5: jle    296abca
    0x296aba7: mov    rax,QWORD PTR [rbx]
    0x296abaa: mov    rax,QWORD PTR [rax-0x18]
    0x296abae: lea    rdi,[rbx+rax*1]
    0x296abb2: add    rdi,0x2c0
    0x296abb9: call   1f314e0 <FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>::edit()@plt>
    0x296abbe: mov    rdi,rax
    0x296abc1: mov    esi,ebp
    0x296abc3: call   1f22120 <eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>::operator[](unsigned int)@plt>
    0x296abc8: jmp    296abcc
    0x296abca: xor    eax,eax
    0x296abcc: add    rsp,0x8
    0x296abd0: pop    rbx
    0x296abd1: pop    rbp
    0x296abd2: ret
    */
    throw "TODO: reconstruct 0x296ab80";
}
// XP2 pending 0x296abe0
GameCore::Game::Climate::Drought * c6::climate::ClimateDataHandler::EditActiveDroughtByIndex(int iDroughtIndex) {
    /* XP2 assembly
    0x296abe0: push   rbp
    0x296abe1: push   rbx
    0x296abe2: push   rax
    0x296abe3: mov    ebp,esi
    0x296abe5: mov    rbx,rdi
    0x296abe8: mov    rax,QWORD PTR [rbx]
    0x296abeb: mov    rax,QWORD PTR [rax-0x18]
    0x296abef: lea    rdi,[rbx+rax*1]
    0x296abf3: add    rdi,0x2f0
    0x296abfa: call   1e42ea0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::size() const@plt>
    0x296abff: cmp    eax,ebp
    0x296ac01: jbe    296ac37
    0x296ac03: mov    rax,QWORD PTR [rbx]
    0x296ac06: mov    rax,QWORD PTR [rax-0x18]
    0x296ac0a: lea    rdi,[rbx+rax*1]
    0x296ac0e: add    rdi,0x2f0
    0x296ac15: mov    esi,ebp
    0x296ac17: call   1ec12a0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::operator[](unsigned int)@plt>
    0x296ac1c: mov    rbp,rsp
    0x296ac1f: mov    rdi,rbp
    0x296ac22: mov    rsi,rax
    0x296ac25: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296ac2a: mov    rdi,rbx
    0x296ac2d: mov    rsi,rbp
    0x296ac30: call   1e0f550 <GameCore::Game::Climate::ClimateDataHandler::EditDroughtByID(GameCore::DroughtID)@plt>
    0x296ac35: jmp    296ac39
    0x296ac37: xor    eax,eax
    0x296ac39: add    rsp,0x8
    0x296ac3d: pop    rbx
    0x296ac3e: pop    rbp
    0x296ac3f: ret
    */
    throw "TODO: reconstruct 0x296abe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ClimateDataModel
// XP2 pending 0x273a880
c6::climate::ClimateDataModel::~ClimateDataModel() {
    /* XP2 assembly
    0x273a880: ret
    */
    throw "TODO: reconstruct 0x273a880";
}
// XP2 pending 0x2730d30
c6::climate::ClimateDataModel::ClimateDataModel() {
    /* XP2 assembly
    0x2730d30: mov    rax,QWORD PTR [rsi]
    0x2730d33: mov    QWORD PTR [rdi],rax
    0x2730d36: mov    rcx,QWORD PTR [rsi+0x8]
    0x2730d3a: mov    rax,QWORD PTR [rax-0x20]
    0x2730d3e: mov    QWORD PTR [rdi+rax*1],rcx
    0x2730d42: mov    rax,QWORD PTR [rsi+0x10]
    0x2730d46: mov    rcx,QWORD PTR [rdi]
    0x2730d49: mov    rcx,QWORD PTR [rcx-0x28]
    0x2730d4d: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d51: mov    rax,QWORD PTR [rsi+0x18]
    0x2730d55: mov    rcx,QWORD PTR [rdi]
    0x2730d58: mov    rcx,QWORD PTR [rcx-0x30]
    0x2730d5c: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d60: mov    rax,QWORD PTR [rsi+0x20]
    0x2730d64: mov    rcx,QWORD PTR [rdi]
    0x2730d67: mov    rcx,QWORD PTR [rcx-0x38]
    0x2730d6b: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d6f: mov    rax,QWORD PTR [rsi+0x28]
    0x2730d73: mov    rcx,QWORD PTR [rdi]
    0x2730d76: mov    rcx,QWORD PTR [rcx-0x40]
    0x2730d7a: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d7e: mov    rax,QWORD PTR [rsi+0x30]
    0x2730d82: mov    rcx,QWORD PTR [rdi]
    0x2730d85: mov    rcx,QWORD PTR [rcx-0x48]
    0x2730d89: mov    QWORD PTR [rdi+rcx*1],rax
    0x2730d8d: ret
    */
    throw "TODO: reconstruct 0x2730d30";
}
// XP2 pending 0x2c87e20
int c6::climate::ClimateDataModel::GetClimateChangeFromTemperature() const {
    /* XP2 assembly
    0x2c87e20: mov    rax,QWORD PTR [rdi]
    0x2c87e23: add    rdi,QWORD PTR [rax-0x18]
    0x2c87e27: jmp    1e63ce0 <GameCore::Game::Climate::ClimateData::GetClimateChangeFromTemperature() const@plt>
    */
    throw "TODO: reconstruct 0x2c87e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::Manager
// XP2 pending 0x296b120
bool c6::climate::Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x296b120: push   rbp
    0x296b121: push   r15
    0x296b123: push   r14
    0x296b125: push   r13
    0x296b127: push   r12
    0x296b129: push   rbx
    0x296b12a: sub    rsp,0xa8
    0x296b131: mov    r14,rdi
    0x296b134: cmp    esi,0x1
    0x296b137: jne    296b41a
    0x296b13d: add    r14,0xb0
    0x296b144: mov    rdi,r14
    0x296b147: call   1e61150 <GameCore::Game::Climate::ClimateDataHandler::EditValues()@plt>
    0x296b14c: mov    rbp,rax
    0x296b14f: add    rbp,0x2a0
    0x296b156: mov    rdi,rbp
    0x296b159: call   1e5c160 <eastl::vector<GameCore::StormID, eastl::allocator>::begin()@plt>
    0x296b15e: mov    rbx,rax
    0x296b161: mov    rdi,rbp
    0x296b164: call   1f4ac10 <eastl::vector<GameCore::StormID, eastl::allocator>::end()@plt>
    0x296b169: mov    r15,rax
    0x296b16c: cmp    rbx,r15
    0x296b16f: je     296b2b0
    0x296b175: lea    r12,[rsp+0x18]
    0x296b17a: lea    r13,[rsp+0xa0]
    0x296b182: mov    QWORD PTR [rsp+0x20],r14
    0x296b187: mov    QWORD PTR [rsp+0x8],r15
    0x296b18c: nop    DWORD PTR [rax+0x0]
    0x296b190: mov    rdi,r12
    0x296b193: mov    rsi,rbx
    0x296b196: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x296b19b: mov    rax,QWORD PTR [r14]
    0x296b19e: mov    rbp,QWORD PTR [rax-0x38]
    0x296b1a2: add    rbp,r14
    0x296b1a5: mov    rdi,r13
    0x296b1a8: mov    rsi,r12
    0x296b1ab: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x296b1b0: mov    rdi,rbp
    0x296b1b3: mov    rsi,r13
    0x296b1b6: call   1e26e70 <GameCore::Game::Climate::StormModel::GetStormByID(GameCore::StormID) const@plt>
    0x296b1bb: mov    rbp,rax
    0x296b1be: test   rbp,rbp
    0x296b1c1: je     296b2a3
    0x296b1c7: mov    esi,0x13b135e4
    0x296b1cc: lea    rdi,[rsp+0x30]
    0x296b1d1: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x296b1d6: mov    rdi,r12
    0x296b1d9: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x296b1de: mov    esi,0x57c6ed
    0x296b1e3: lea    rdi,[rsp+0x78]
    0x296b1e8: mov    edx,eax
    0x296b1ea: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x296b1ef: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x296b1f4: mov    edx,DWORD PTR [rbp+0xc]
    0x296b1f7: lea    rdi,[rsp+0x10]
    0x296b1fc: mov    rsi,rax
    0x296b1ff: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x296b204: mov    esi,0x8c468e3c
    0x296b209: lea    rdi,[rsp+0x58]
    0x296b20e: lea    rdx,[rsp+0x10]
    0x296b213: call   1f4c9a0 <GameCore::Reporting::Value::Value(unsigned int, GameCore::PlotCoord const&)@plt>
    0x296b218: mov    r15,r12
    0x296b21b: mov    r12,r13
    0x296b21e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x296b223: mov    rdi,rax
    0x296b226: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x296b22b: mov    r13,rax
    0x296b22e: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x296b233: mov    rdi,r13
    0x296b236: mov    esi,eax
    0x296b238: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x296b23d: mov    esi,DWORD PTR [rbp+0xc]
    0x296b240: mov    rdi,rax
    0x296b243: call   1e2b620 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    0x296b248: mov    esi,0xd6fcf3e4
    0x296b24d: lea    rdi,[rsp+0x38]
    0x296b252: mov    edx,eax
    0x296b254: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x296b259: mov    rdi,QWORD PTR [rsp+0x30]
    0x296b25e: lea    r13,[rsp+0x78]
    0x296b263: mov    rsi,r13
    0x296b266: lea    rbp,[rsp+0x58]
    0x296b26b: mov    rdx,rbp
    0x296b26e: lea    r14,[rsp+0x38]
    0x296b273: mov    rcx,r14
    0x296b276: call   1e8ec80 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x296b27b: mov    rdi,r14
    0x296b27e: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b283: mov    rdi,rbp
    0x296b286: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b28b: mov    rdi,r13
    0x296b28e: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b293: mov    r13,r12
    0x296b296: mov    r12,r15
    0x296b299: mov    r15,QWORD PTR [rsp+0x8]
    0x296b29e: mov    r14,QWORD PTR [rsp+0x20]
    0x296b2a3: add    rbx,0x8
    0x296b2a7: cmp    r15,rbx
    0x296b2aa: jne    296b190
    0x296b2b0: mov    rdi,r14
    0x296b2b3: call   1e61150 <GameCore::Game::Climate::ClimateDataHandler::EditValues()@plt>
    0x296b2b8: mov    rbp,rax
    0x296b2bb: add    rbp,0x2f0
    0x296b2c2: mov    rdi,rbp
    0x296b2c5: call   1f77ff0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::begin()@plt>
    0x296b2ca: mov    rbx,rax
    0x296b2cd: mov    rdi,rbp
    0x296b2d0: call   1e580f0 <eastl::vector<GameCore::DroughtID, eastl::allocator>::end()@plt>
    0x296b2d5: mov    r15,rax
    0x296b2d8: cmp    rbx,r15
    0x296b2db: je     296b41a
    0x296b2e1: lea    r12,[rsp+0x18]
    0x296b2e6: lea    r13,[rsp+0x98]
    0x296b2ee: mov    QWORD PTR [rsp+0x8],r15
    0x296b2f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x296b300: mov    rdi,r12
    0x296b303: mov    rsi,rbx
    0x296b306: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296b30b: mov    rax,QWORD PTR [r14]
    0x296b30e: mov    rbp,QWORD PTR [rax-0x40]
    0x296b312: add    rbp,r14
    0x296b315: mov    rdi,r13
    0x296b318: mov    rsi,r12
    0x296b31b: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x296b320: mov    rdi,rbp
    0x296b323: mov    rsi,r13
    0x296b326: call   1f87be0 <GameCore::Game::Climate::DroughtModel::GetDroughtByID(GameCore::DroughtID) const@plt>
    0x296b32b: mov    rbp,rax
    0x296b32e: test   rbp,rbp
    0x296b331: je     296b40d
    0x296b337: mov    esi,0x7f2abd3
    0x296b33c: lea    rdi,[rsp+0x28]
    0x296b341: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x296b346: mov    rdi,r12
    0x296b349: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x296b34e: mov    esi,0x57c6ed
    0x296b353: lea    rdi,[rsp+0x78]
    0x296b358: mov    edx,eax
    0x296b35a: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x296b35f: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x296b364: mov    edx,DWORD PTR [rbp+0x10]
    0x296b367: lea    rdi,[rsp+0x10]
    0x296b36c: mov    rsi,rax
    0x296b36f: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x296b374: mov    esi,0x8c468e3c
    0x296b379: lea    rdi,[rsp+0x58]
    0x296b37e: lea    rdx,[rsp+0x10]
    0x296b383: call   1f4c9a0 <GameCore::Reporting::Value::Value(unsigned int, GameCore::PlotCoord const&)@plt>
    0x296b388: mov    r12,r13
    0x296b38b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x296b390: mov    rdi,rax
    0x296b393: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x296b398: mov    r13,rax
    0x296b39b: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x296b3a0: mov    rdi,r13
    0x296b3a3: mov    esi,eax
    0x296b3a5: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x296b3aa: mov    esi,DWORD PTR [rbp+0x10]
    0x296b3ad: mov    rdi,rax
    0x296b3b0: call   1e2b620 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    0x296b3b5: mov    esi,0xd6fcf3e4
    0x296b3ba: lea    rdi,[rsp+0x38]
    0x296b3bf: mov    edx,eax
    0x296b3c1: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x296b3c6: mov    rdi,QWORD PTR [rsp+0x28]
    0x296b3cb: lea    r13,[rsp+0x78]
    0x296b3d0: mov    rsi,r13
    0x296b3d3: lea    rbp,[rsp+0x58]
    0x296b3d8: mov    rdx,rbp
    0x296b3db: lea    r15,[rsp+0x38]
    0x296b3e0: mov    rcx,r15
    0x296b3e3: call   1e8ec80 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x296b3e8: mov    rdi,r15
    0x296b3eb: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b3f0: mov    rdi,rbp
    0x296b3f3: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b3f8: mov    rdi,r13
    0x296b3fb: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b400: mov    r13,r12
    0x296b403: lea    r12,[rsp+0x18]
    0x296b408: mov    r15,QWORD PTR [rsp+0x8]
    0x296b40d: add    rbx,0x8
    0x296b411: cmp    r15,rbx
    0x296b414: jne    296b300
    0x296b41a: mov    al,0x1
    0x296b41c: add    rsp,0xa8
    0x296b423: pop    rbx
    0x296b424: pop    r12
    0x296b426: pop    r13
    0x296b428: pop    r14
    0x296b42a: pop    r15
    0x296b42c: pop    rbp
    0x296b42d: ret
    0x296b42e: jmp    296b430
    0x296b430: mov    rbx,rax
    0x296b433: lea    rdi,[rsp+0x38]
    0x296b438: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b43d: jmp    296b44e
    0x296b43f: mov    rbx,rax
    0x296b442: jmp    296b458
    0x296b444: jmp    296b44b
    0x296b446: mov    rbx,rax
    0x296b449: jmp    296b458
    0x296b44b: mov    rbx,rax
    0x296b44e: lea    rdi,[rsp+0x58]
    0x296b453: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b458: lea    rdi,[rsp+0x78]
    0x296b45d: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x296b462: mov    rdi,rbx
    0x296b465: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x296b120";
}
// XP2 pending 0x29718e0
bool c6::climate::Manager::IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const {
    /* XP2 assembly
    0x29718e0: mov    esi,DWORD PTR [rsi]
    0x29718e2: jmp    1ee74b0 <GameCore::Game::Climate::Manager::IsFeatureValid(GameCore::RandomEventTypes, GameCore::FeatureTypes) const@plt>
    */
    throw "TODO: reconstruct 0x29718e0";
}
// XP2 pending 0x29719e0
String::Basic c6::climate::Manager::GetDirectionString(GameCore::DirectionTypes eDirection) {
    /* XP2 assembly
    0x29719e0: push   rbx
    0x29719e1: mov    rbx,rdi
    0x29719e4: cmp    edx,0x5
    0x29719e7: ja     2971a04
    0x29719e9: mov    eax,edx
    0x29719eb: lea    rcx,[rip+0x5c45ae]        # 2f35fa0 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x130>
    0x29719f2: movsxd rax,DWORD PTR [rcx+rax*4]
    0x29719f6: add    rax,rcx
    0x29719f9: jmp    rax
    0x29719fb: lea    rsi,[rip+0x5c53ec]        # 2f36dee <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x5ae>
    0x2971a02: jmp    2971a38
    0x2971a04: lea    rsi,[rip+0x48b347]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2971a0b: jmp    2971a38
    0x2971a0d: lea    rsi,[rip+0x5c53f3]        # 2f36e07 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x5c7>
    0x2971a14: jmp    2971a38
    0x2971a16: lea    rsi,[rip+0x5c53fd]        # 2f36e1a <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x5da>
    0x2971a1d: jmp    2971a38
    0x2971a1f: lea    rsi,[rip+0x5c540d]        # 2f36e33 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x5f3>
    0x2971a26: jmp    2971a38
    0x2971a28: lea    rsi,[rip+0x5c541d]        # 2f36e4c <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x60c>
    0x2971a2f: jmp    2971a38
    0x2971a31: lea    rsi,[rip+0x5c5427]        # 2f36e5f <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x61f>
    0x2971a38: mov    rdi,rbx
    0x2971a3b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2971a40: mov    rax,rbx
    0x2971a43: pop    rbx
    0x2971a44: ret
    */
    throw "TODO: reconstruct 0x29719e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ResourceModel
// XP2 pending 0x2730dc0
c6::climate::ResourceModel::~ResourceModel() {
    /* XP2 assembly
    0x2730dc0: ret
    */
    throw "TODO: reconstruct 0x2730dc0";
}
// XP2 pending 0x2c87c30
int c6::climate::ResourceModel::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    /* XP2 assembly
    0x2c87c30: mov    rax,QWORD PTR [rdi]
    0x2c87c33: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c37: jmp    1e62cc0 <GameCore::Game::Climate::ClimateData::GetPlayerResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2c87c30";
}
// XP2 pending 0x2cb7330
int c6::climate::ResourceModel::GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    /* XP2 assembly
    0x2cb7330: mov    rax,QWORD PTR [rdi]
    0x2cb7333: add    rdi,QWORD PTR [rax-0x18]
    0x2cb7337: jmp    1ec1e00 <GameCore::Game::Climate::ClimateData::GetPlayerRawResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2cb7330";
}
// XP2 pending 0x2c87c50
int c6::climate::ResourceModel::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    /* XP2 assembly
    0x2c87c50: mov    rax,QWORD PTR [rdi]
    0x2c87c53: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c57: jmp    1f47d90 <GameCore::Game::Climate::ClimateData::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2c87c50";
}
// XP2 pending 0x2c87c60
int c6::climate::ResourceModel::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c87c60: mov    rax,QWORD PTR [rdi]
    0x2c87c63: add    rdi,QWORD PTR [rax-0x18]
    0x2c87c67: jmp    1e00600 <GameCore::Game::Climate::ClimateData::GetPlayerCarbonSequestered(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c87c60";
}
// XP2 pending 0x2730cf0
c6::climate::ResourceModel::ResourceModel() {
    /* XP2 assembly
    0x2730cf0: mov    rax,QWORD PTR [rsi]
    0x2730cf3: mov    QWORD PTR [rdi],rax
    0x2730cf6: ret
    */
    throw "TODO: reconstruct 0x2730cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::SeaLevelModel
// XP2 pending 0x2730de0
c6::climate::SeaLevelModel::~SeaLevelModel() {
    /* XP2 assembly
    0x2730de0: ret
    */
    throw "TODO: reconstruct 0x2730de0";
}
// XP2 pending 0x2730cd0
c6::climate::SeaLevelModel::SeaLevelModel() {
    /* XP2 assembly
    0x2730cd0: mov    rax,QWORD PTR [rsi]
    0x2730cd3: mov    QWORD PTR [rdi],rax
    0x2730cd6: ret
    */
    throw "TODO: reconstruct 0x2730cd0";
}
#endif // XP2 scaffold
