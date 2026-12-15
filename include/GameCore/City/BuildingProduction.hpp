#pragma once

#include "GameCore/Game/BuildingStats.hpp"
#include "GameCore/City/ProductionRules.hpp"
#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/Player/ResourceEffects.hpp"
#include "GameCore/PlotCoord.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace GameCore::City { struct BuildQueue; struct Buildings; }
namespace GameCore::Player { class Resources; }
namespace GameCore::Definition { struct Building_XP2; }
namespace GameCore::Map::Terrain { struct Manager; }

namespace Simulation {

using GameCore::PlotCoord;
namespace Relics { struct Buildings; struct Rules; }

struct BuildingStartCost {
    std::int32_t building;
    std::int32_t resource;
    std::int32_t amount;
};

struct CompletionYields {
    std::vector<std::int32_t> buildings{};
    std::int32_t building_fallback = 0;
    void ChangeYieldPerBuildingComplete(std::int32_t yield, std::int32_t delta);
};

enum class BuildingEvent : std::uint32_t {
    feature_removed = 0x878cd252, started = 0x07c83dae, removed = 0xe074eef4, progress = 0x4d2a6519,
    plot_progress = 0xe66012a7, order_removed = 0x2842ce14, revealed = 0x037a1bee,
    finished = 0x3182bc8e, coastal_started = 0x731d8604, coastal_progress = 0x61f2c9bf,
    coastal_removed = 0x7c6d0e38
};

struct BuildingWork {
    std::string type{};
    std::span<const BuildingStartCost> costs{};
    GameCore::Player::Resources* resources = nullptr;
    ResourceEffects resource_effects{};
    std::int32_t center = -1;
    // District plots in prerequisite lookup order, already filtered for this definition.
    std::span<const std::int32_t> district_plots{};
    std::span<const std::int32_t> exclusive{};
    bool religious = false;
    std::span<const std::int32_t> religious_buildings{};
    bool shutting_down = false;
    bool visibility_disabled = false;
    std::function<std::int32_t(std::int32_t plot)> revealed{};
    std::function<void(std::int32_t building, std::int32_t plot, bool is_new)> place{};
    std::function<void(std::int32_t building, std::int32_t plot)> remove{};
    std::function<void(std::int32_t building, std::int32_t plot, bool)> removing{}; // Game +0x210
    std::function<std::int32_t(std::int32_t plot)> wonder{};
    std::function<void(std::int32_t plot)> clear_wonder{};
    std::function<void(std::int32_t building, std::int32_t plot, std::int32_t percent)> update{};
    std::function<void(std::int32_t building, std::int32_t plot, bool constructed)> game_constructed{};
    std::function<void(std::int32_t building, std::uint32_t city)> player_constructed{};
    std::function<void(BuildingEvent, std::int32_t building, std::int32_t plot, std::int32_t value)> report{};
};

// Borrowed for one update. Positive completion bonuses use the definition's
// original cost and a player yield sink, independently of recurring city yields.
struct BuildingCompletion {
    GameCore::City::Buildings& buildings;
    std::int32_t game_era;
    BuildingStats* stats = nullptr;
    std::int32_t definition_cost = 0;
    Economic economic{100};
    std::span<const std::int32_t> yield_percent{};
    std::function<void(std::int32_t yield, std::int32_t amount_q8)> grant_yield{};
    const BuildingWork* work = nullptr;
    std::int32_t yield_fallback = 0;
    const CompletionYields* completion_yields = nullptr; // Shared by the city's building definitions.
    [[nodiscard]] std::int32_t GetYieldPerBuildingComplete(std::int32_t yield) const noexcept;
};

// The completion binding is per definition because the prerequisite plots,
// build costs and placement hooks can change when a new front is exposed.
struct BuildingDefinition {
    ProductionRules rules{};
    const BuildingCompletion* completion = nullptr;
    std::int32_t technology = -1, civic = -1;
    bool internal = false, capital = false;
    std::span<const std::int32_t> prerequisites{};
    std::int32_t max_player = -1, max_world = -1;
    std::int32_t trait = -1;
    std::span<const std::int32_t> replaces{};
    std::optional<std::int32_t> obsolete_chronology{}, government_tier_sorting{};
    bool unlocks_from_effect = false;
    std::int32_t outer_defense_hp = 0, outer_defense_strength = 0;
    std::int32_t adjacent_district = -1, city_adjacent_terrain = -1;
    bool requires_adjacent_river = false, requires_religion = false, blocks_coastal_flooding = false;
    // Resolved Building_XP2 row, zero multipliers when absent.
    std::int32_t cost_per_tile = 0, cost_per_sea_level = 0;
    bool requires_placement = false, nuclear_reactor = false;
    std::int32_t civic_era = -1, tech_era = -1;
    // The cheapest building grant also checks raw names, including unresolved references.
    std::optional<std::string> prerequisite_civic_name{}, prerequisite_tech_name{};
    void BindXP2(const GameCore::Definition::Building_XP2& row) noexcept;
};

}

namespace GameCore::City { struct Combat; }

namespace Simulation {
struct CityDefenses;
namespace Wonders { struct Construction; }
}

namespace GameCore::Game::Climate { struct Manager; }

namespace GameCore::City {

struct Placement;

struct Instance;

} // namespace GameCore::City

namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation {

struct OuterDefenseRepair;

struct PlayerBuildingProduction {
    std::vector<std::int32_t> build_buildings{}, banned{}, district_bans{};
    std::int32_t urban_defenses = 0;
    std::span<GameCore::City::BuildQueue* const> cities{};
    [[nodiscard]] static bool ObsoleteWonders(const BuildingTraits&, const BuildingDefinition*);
    void SetCanEverConstruct(std::span<const BuildingDefinition>, const BuildingTraits&);
    [[nodiscard]] std::int32_t GetBuildBuilding(std::int32_t index) const;
    [[nodiscard]] bool CanEverConstruct(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetCityUrbanDefenses() const noexcept;
    [[nodiscard]] std::int32_t GetNumBuildings(std::int32_t index) const;
    void SetCityProductionBanned(std::int32_t index, bool ban);
    [[nodiscard]] bool IsCityProductionBanned(std::int32_t index) const;
    void SetDistrictBuildingBanned(std::int32_t district, bool ban);
    [[nodiscard]] bool IsDistrictBuildingBanned(std::int32_t district) const;
};

struct BuildingTerrain {
    const GameCore::Map::Improvement::Yields& world;
    const GameCore::Map::Terrain::Manager& manager;
    void EnumerateCityCoastalLowlands(WorkerCityID, const std::function<void(PlotCoord)>&) const;
};

struct CoastalBuildingSite {
    const BuildingTerrain& terrain;
    WorkerCityID city;
    bool found = false;
    void operator()(PlotCoord);
};

struct CoastalBuildingCost {
    const BuildingTerrain& terrain;
    WorkerCityID city;
    std::int32_t& count;
    CoastalBuildingCost(const BuildingTerrain& terrain, WorkerCityID city, std::int32_t& count);
    CoastalBuildingCost(const CoastalBuildingCost&);
    CoastalBuildingCost(CoastalBuildingCost&&) noexcept;
    void operator()(PlotCoord) const;
};

struct BuildingProduction {
    std::span<const BuildingDefinition> definitions;
    bool major = true;
    std::function<bool(std::int32_t)> can_ever_construct{}, banned{}, district_banned{};
    std::function<bool(std::int32_t)> has_tech{}, has_civic{};
    std::function<std::int32_t(std::int32_t)> player_count{}, world_count{};
    std::span<GameCore::City::BuildQueue* const> cities{};
    // Additional host restrictions, after native checks for a fresh order.
    std::function<bool(std::int32_t index, bool queued)> requirements{};
    std::function<bool(std::int32_t plot)> flooded{}, fallout{}, enemy_present{};
    std::function<void(std::int32_t index)> report_front{};
    std::function<std::int32_t(std::int32_t index)> build_building{};
    Wonders::Construction* wonders = nullptr;
    const PlayerBuildingProduction* player = nullptr;
    const OuterDefenseRepair* defense = nullptr;
    // The wonder binding already includes the city, game, map and optional climate.
    GameCore::City::Instance* city = nullptr;
    GameCore::City::Placement* game = nullptr;
    GameCore::Game::Climate::Manager* climate = nullptr;
    std::span<const std::int32_t> government_tier_sorting{};
    // With this binding the queue derives costs from completion.definition_cost and speed.
    const BuildingCosts* costs = nullptr;
    std::function<std::int32_t()> production_yield_q8{}; // Building production for removal cost warnings.
    Relics::Buildings* great_works = nullptr;
    const Relics::Rules* slot_rules = nullptr;
    const CityDefenses* defenses = nullptr;
    const GameCore::City::Combat* combat = nullptr; // Unbound city, otherwise use the live city turn state.
    std::uint32_t city_id = UINT32_MAX;
    std::function<std::optional<bool>(std::int32_t building)> culture_bomb_trigger{};
    std::function<void(std::int32_t plot, bool)> culture_bomb{};
    std::function<void(BuildingEvent, std::int32_t building, std::int32_t plot,
        std::int32_t lowland, std::int32_t percent)> report_coastal{};
    std::span<const std::uint32_t> civic_hashes{}, tech_hashes{}; // Definition order.
    void OnBuildingRemoved(std::int32_t index, std::int32_t plot, bool completed) const;
    void OnConstructionChanged(std::int32_t index, std::int32_t plot, std::int32_t percent, bool started) const;
    void OnConstructionComplete(GameCore::City::BuildQueue&, std::int32_t index, std::int32_t plot, bool transfer) const;
    void OnPostConstructionComplete(std::int32_t index, bool transfer) const;
};

struct CoastalConstruction {
    const BuildingProduction& production;
    GameCore::Game::Climate::Manager& climate;
    std::int32_t building, plot;
    void Changed(std::int32_t lowland, std::int32_t percent, bool started) const;
    void Complete(std::int32_t lowland) const;
    void Removed(std::int32_t lowland) const;
};

} // namespace Simulation
