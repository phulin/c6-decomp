#pragma once

#include "c6/growth.hpp"
#include "c6/movement.hpp"
#include "c6/unit_activation.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <vector>

namespace c6::terrain { struct Builder; }
namespace c6::trade { struct Manager; }
namespace c6::initialization { struct StartingUnit; }
namespace c6::skip_turn { struct Manager; }
namespace c6::stats { struct Stats; }
namespace c6::plot_yield { struct Rules; }

namespace c6::climate {

using Int = std::int32_t;
using Hash = std::uint32_t;
inline constexpr Hash sea_level = 0x876c673a;

struct Level {
    Int type, max_percent, points;
};

struct Effect {
    float max_average;
    Int co2_percent;
};

struct Event {
    Int type;
    Hash hash;
    Int points, ice_loss;
    Int severity = 0, fertility_removal_chance = 0;
    bool halt_flood_fertility = false, halt_storm_fertility = false;
    Hash effect_operator = sea_level;
};

struct CoastalLowland {
    Int type;
    Hash flood_event, submerge_event;
};

struct Lowland {
    Int type, plot;
    bool flooded = false, submerged = false, protected_from_flooding = false;
};

struct Ice {
    Int plot, event;
};

struct Carbon {
    Int owner, amount;
};

// Supplied map managers and signal subscribers. Plot arguments are dense map indices.
struct MapEffects {
    std::function<bool(WorkerCityID)> has_flood_protection{};
    std::function<void(WorkerCityID, Int)> protected_city{};
    std::function<void(Int plot, bool submerged, bool value)> report_change{};
    std::function<void(Int)> set_valid_domains{}, pillage_improvement{}, pillage_district{};
    std::function<void(Int)> remove_improvement{}, remove_district{}, remove_portals{};
    std::function<void(Int plot, bool before)> submerge_signal{};
    std::function<void(Int plot, Int layer)> displace_units{};
    std::function<void(Int plot, Int type, Int count)> resource_changed{};
    std::function<void(Int)> report_melt{}, sea_level_signal{};
    std::function<void(const Event&)> report_event{};
    std::function<void(Int plot, bool)> report_protection{};

    // Bind the terrain builder for live submergence. The isolated plot
    // callbacks above can still supply map effects when no roster exists.
    terrain::Builder* terrain = nullptr;
    trade::Manager* trade = nullptr;
    std::function<skip_turn::Manager&(initialization::StartingUnit&)> operations{};
    std::function<void(Int operation, skip_turn::Manager&)> abort_mission{};
};

struct Manager {
    ResourceClimate& resources;
    plot_yield::Rules* map = nullptr;
    // Optional parallel view in dense plot order for roads and terrain.
    std::span<movement::Plot> movement_plots{};
    MapEffects effects{};

    // Collections in native definition order. ResourceClimate holds the fuel joins.
    std::vector<Level> levels{};
    std::vector<Effect> deforestation_effects{};
    std::vector<Event> events{};
    std::vector<CoastalLowland> coastal_types{};
    std::set<Int> removable_features{}, sea_resources{};
    std::optional<Int> co2_per_degree{};
    std::map<Int, Int> realism_points{};
    Int realism = -1;
    std::vector<Int> ever_alive{}, ever_alive_majors{};
    std::vector<const stats::Stats*> alive_barbarians{};

    std::vector<Carbon> sequestered{};
    std::function<void(Int player, Int amount)> report_sequestered{};
    std::array<Int, 64> this_co2{}, last_co2{};
    Int worst_last_co2 = 0, average_last_co2 = 0;
    Int forested_tiles = -1, first_resource_turn = -1, cumulative_points = 0;
    Int co2_modifier = 0, deforestation_type = -1;
    Int next_ice_loss_turns = -1, next_sea_level_turns = -1;
    Int last_sea_level_points = -1, last_severity = 0;
    bool halt_flood_fertility = false, halt_storm_fertility = false;
    Int fertility_removal_chance = 0;
    std::vector<Lowland> lowlands{};
    std::vector<Ice> ice{};
    std::set<Int> volatile_features{};
    Int tiles_flooded = 0, tiles_submerged = 0;

    void SequesterCarbon(Int player, Int amount, bool major);
    [[nodiscard]] Int GetPlayerCarbonSequestered(Int player) const;
    [[nodiscard]] Int GetPlayerResourceConsumption(Int player, Int resource, bool turn) const;
    [[nodiscard]] Int GetPlayerRawResourceConsumption(Int player, Int resource, bool turn) const;
    [[nodiscard]] Int GetPlayerResourceCO2Footprint(Int player, Int resource, bool turn) const;
    [[nodiscard]] Int GetPlayerCO2Footprint(Int player, bool turn) const;
    [[nodiscard]] Int GetPlayerThisTurnCO2(Int player) const;
    [[nodiscard]] Int GetPlayerLastTurnCO2(Int player) const;
    [[nodiscard]] Int GetLastTurnWorstCO2() const;
    [[nodiscard]] Int GetLastTurnAverageCO2() const;
    [[nodiscard]] Int GetTotalCO2Footprint() const;
    [[nodiscard]] float GetTemperatureChange() const;
    [[nodiscard]] Int GetClimateChangeFromTemperature() const;
    [[nodiscard]] Int GetClimateChangeFromRealism() const;
    [[nodiscard]] Int GetClimateChangeLevel() const;
    [[nodiscard]] Int GetClimateChangeForLastSeaLevelEvent() const;
    // Linux XP2 RVA 0x2974520
    [[nodiscard]] Int GetSeverityForLastSeaLevelEvent() const { return last_severity; }
    [[nodiscard]] Int GetFloodBarrierCostMultiplier(const plot_yield::Rules&, WorkerCityID,
        Int per_tile, Int per_sea_level) const;
    [[nodiscard]] Int GetCO2FootprintModifier() const;
    [[nodiscard]] Int GetTotalForestedTiles() const;
    [[nodiscard]] Int GetTurnFirstResourceConsumed() const;
    [[nodiscard]] Int GetCurrentTurnDeforestationPoints();
    void DoTurn(Int turn, std::span<const Int> alive_majors, Int setting);

    void AddIce(Int plot, Int event);
    [[nodiscard]] Int GetIceLossEvent(Int plot) const;
    void MeltIce(Int event);
    [[nodiscard]] const Lowland* GetCoastalLowLand(Int plot) const;
    [[nodiscard]] Lowland* EditCoastalLowLand(Int plot);
    [[nodiscard]] Int GetCoastalLowlandType(Int plot) const;
    [[nodiscard]] bool IsFlooded(Int plot) const;
    [[nodiscard]] bool IsSubmerged(Int plot) const;
    void ChangeTilesFlooded(Int delta);
    void ChangeTilesSubmerged(Int delta);
    void SetFlooded(Int plot, bool value);
    void SetProtected(Int plot, bool value);
    void SetSubmerged(Int plot, bool value);
    void FloodTile(Int plot);
    void SubmergeTile(Int plot);
    void FloodCoast(Int type);
    void SubmergeCoast(Int type);
    // False leaves unsupported event operators for the caller.
    bool TriggerEvent(const world::PossibleEvent& event);
};

} // namespace c6::climate
