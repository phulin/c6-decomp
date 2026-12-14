#pragma once

#include "GameCore/StormID.hpp"
#include "FAutoArchive.hpp"
#include "FixedPointT.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Unit/Movement.hpp"
#include "GameCore/Map/Plot/RiverInfo.hpp"
#include "GameCore/Unit/Activation.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <new>
#include <optional>
#include <set>
#include <span>
#include <vector>

namespace Simulation { struct BuildingDefinition; enum class BuildingEvent : std::uint32_t; }
namespace GameCore::Map::Terrain { struct Builder; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Trade { struct Manager; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Unit::Operations { struct Manager; }
namespace GameCore::Player { struct Stats; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace GameCore::Game::Climate {

struct ClimateData;

struct Storm;

struct Drought;

struct OneOff;

} // namespace GameCore::Game::Climate

namespace Simulation::Weather {
struct Pending;
}

namespace Simulation::Climate {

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
    Hash hash = 0;
};

[[nodiscard]] Int CoastalLowlandTypeIndex(std::span<const CoastalLowland> definitions, Hash key);

struct Lowland {
    Int type, plot;
    bool flooded = false, submerged = false, protected_from_flooding = false;
    Int original_terrain = -1;
    PlotViews::RiverInfo original_rivers{};
};

enum class LowlandChange { added, updated, removed };

struct BestPlotEntry {
    Int plot;
    Hash priority;
    BestPlotEntry();

    static BestPlotEntry* UninitializedMove(BestPlotEntry*, BestPlotEntry*, BestPlotEntry*);
    static BestPlotEntry* MoveBackward(BestPlotEntry*, BestPlotEntry*, BestPlotEntry*);
    static BestPlotEntry* MoveBackwardGeneric(BestPlotEntry*, BestPlotEntry*, BestPlotEntry*);
    static BestPlotEntry* MoveBackwardChooser(BestPlotEntry*, BestPlotEntry*, BestPlotEntry*);
    static BestPlotEntry* MoveBackwardImpl(BestPlotEntry*, BestPlotEntry*, BestPlotEntry*);
    static BestPlotEntry* Move(BestPlotEntry*, BestPlotEntry*, BestPlotEntry*);
    static BestPlotEntry* MoveGeneric(BestPlotEntry*, BestPlotEntry*, BestPlotEntry*);
    static BestPlotEntry* MoveChooser(BestPlotEntry*, BestPlotEntry*, BestPlotEntry*);
    static BestPlotEntry* MoveImpl(BestPlotEntry*, BestPlotEntry*, BestPlotEntry*);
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
    GameCore::Map::Terrain::Builder* terrain = nullptr;
    GameCore::Trade::Manager* trade = nullptr;
    std::function<GameCore::Unit::Operations::Manager&(GameCore::Unit::Instance&)> operations{};
    std::function<void(Int operation, GameCore::Unit::Operations::Manager&)> abort_mission{};
    std::function<void(PlotCoord, Int type, LowlandChange)> report_lowland{};
    std::function<void(Int player, PlotCoord, Int type, Int event)> flood_notification{};
    std::function<void(Int player)> report_flood{};
    std::function<void(WorkerCityID)> report_protected{};
    std::function<void(BuildingEvent, WorkerCityID, Int building, PlotCoord site,
                       PlotCoord tile, Int percent)> report_coastal{};
};

struct ClimateData {
    explicit ClimateData(ResourceClimate&);
    ClimateData(ResourceClimate&, FAutoArchive& parent);
    ~ClimateData();
    ClimateData(const ClimateData&) = delete;
    ClimateData& operator=(const ClimateData&) = delete;

    ResourceClimate& resources;
    std::optional<Int> co2_per_degree{};
    std::map<Int, Int> realism_points{};
    Int realism = -1;
    std::vector<Int> ever_alive_majors{};
    std::vector<Carbon> sequestered{};
    std::array<Int, 64> this_co2{}, last_co2{};
    Int worst_last_co2 = 0, average_last_co2 = 0;
    Int forested_tiles = -1, first_resource_turn = -1, cumulative_points = 0;
    Int co2_modifier = 0, deforestation_type = -1;
    Int next_ice_loss_turns = -1, next_sea_level_turns = -1;
    Int last_sea_level_points = -1, last_severity = 0;
    bool halt_flood_fertility = false, halt_storm_fertility = false;
    Int fertility_removal_chance = 0;
    Int tiles_flooded = 0, tiles_submerged = 0;
    std::vector<GameCore::Game::Climate::Storm> storms;
    std::vector<GameCore::StormID> active_storms;
    std::vector<GameCore::Game::Climate::Drought> droughts;
    std::vector<Int> active_droughts;
    std::vector<GameCore::Game::Climate::OneOff> one_offs;
    std::vector<Int> active_one_offs;
    std::vector<Weather::Pending> pending;
    // Resolved map configuration override and MapTemperature definition value.
    std::optional<float> starting_temperature_average{}, map_temperature_average{};

    void Initialize(GameCore::Game::Climate::ClimateData*);
    void InitializeLists(GameCore::Game::Climate::ClimateData*, Int turn);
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
    FixedPointT<8> GetCurrentAverageTemperature() const;
    Int GetDeforestationType() const;
    Int GetNextIceLossTurns() const;
    Int GetNextSeaLevelRiseTurns() const;
    [[nodiscard]] float GetTemperatureChange() const;
    [[nodiscard]] Int GetClimateChangeFromTemperature() const;
    [[nodiscard]] Int GetClimateChangeFromRealism() const;
    [[nodiscard]] Int GetClimateChangeLevel() const;
    [[nodiscard]] Int GetCO2FootprintModifier() const;
    [[nodiscard]] Int GetTotalForestedTiles() const;
    [[nodiscard]] Int GetCumulativeDeforestationPoints() const;
    // Linux XP2 RVA 0x2c87e30
    [[nodiscard]] Int GetTilesFlooded() const { return tiles_flooded; }
    // Linux XP2 RVA 0x2c87e40
    [[nodiscard]] Int GetTilesSubmerged() const { return tiles_submerged; }
    // Linux XP2 RVA 0x29752c0
    [[nodiscard]] Int GetTurnFirstResourceConsumed() const { return first_resource_turn; }
    // Linux XP2 RVA 0x29752f0
    [[nodiscard]] Int GetClimateChangeForLastSeaLevelEvent() const { return last_sea_level_points; }
    // Linux XP2 RVA 0x2975320
    [[nodiscard]] Int GetSeverityForLastSeaLevelEvent() const { return last_severity; }
    // Linux XP2 RVA 0x29753a0
    [[nodiscard]] bool HaltStormFertility() const { return halt_storm_fertility; }
    // Linux XP2 RVA 0x2dea550
    [[nodiscard]] bool HaltFloodFertility() const { return halt_flood_fertility; }
    // Linux XP2 RVA 0x29753c0
    [[nodiscard]] Int GetFertilityRemovalChance() const { return fertility_removal_chance; }
    // Linux XP2 RVA 0x2a13b70
    [[nodiscard]] const std::array<Int, 4>& GetCO2ByUsageTypeList() const {
        return resources.co2_by_usage;
    }

private:
    FAutoArchive* parent_archive = nullptr;
};

}

namespace GameCore::Game::Climate {

// Non-owning model views share the manager's single set of climate values.
struct ClimateDataModel {
    // Linux XP2 RVA 0x2975250
    explicit ClimateDataModel(const Simulation::Climate::ClimateData& data) : values(data) {}
    const Simulation::Climate::ClimateData& values;
    // Linux XP2 RVA 0x2730910
    [[nodiscard]] const Simulation::Climate::ClimateData& GetValues() const { return values; }
    // Linux XP2 RVA 0x243d5d0
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeLevel() const { return values.GetClimateChangeLevel(); }
    // Linux XP2 RVA 0x2975300
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeFromRealism() const {
        return values.GetClimateChangeFromRealism();
    }

public:
    // XP2 declaration 0x2730d30
    static void Construct();
    // XP2 declaration 0x273a880
    void Destruct();
    Simulation::Climate::Int GetClimateChangeFromTemperature() const;
};

struct AtmosphereModel {
    const Simulation::Climate::ClimateData& values;
    // Linux XP2 RVA 0x243d090
    [[nodiscard]] Simulation::Climate::Int GetPlayerCO2Footprint(Simulation::Climate::Int player, bool turn) const {
        return values.GetPlayerCO2Footprint(player, turn);
    }
    // Linux XP2 RVA 0x2939640
    [[nodiscard]] Simulation::Climate::Int GetPlayerThisTurnCO2(Simulation::Climate::Int player) const {
        return values.GetPlayerThisTurnCO2(player);
    }
    // Linux XP2 RVA 0x2939670
    [[nodiscard]] Simulation::Climate::Int GetPlayerLastTurnCO2(Simulation::Climate::Int player) const {
        return values.GetPlayerLastTurnCO2(player);
    }
    // Linux XP2 RVA 0x29396a0
    [[nodiscard]] Simulation::Climate::Int GetLastTurnWorstCO2() const { return values.GetLastTurnWorstCO2(); }
    // Linux XP2 RVA 0x29396c0
    [[nodiscard]] Simulation::Climate::Int GetLastTurnAverageCO2() const { return values.GetLastTurnAverageCO2(); }
    // Linux XP2 RVA 0x2a13b60
    [[nodiscard]] Simulation::Climate::Int GetTotalCO2Footprint() const { return values.GetTotalCO2Footprint(); }
    // Linux XP2 RVA 0x29744a0
    [[nodiscard]] float GetTemperatureChange() const { return values.GetTemperatureChange(); }
    // Linux XP2 RVA 0x29743a0
    [[nodiscard]] Simulation::Climate::Int GetTurnFirstResourceConsumed() const {
        return values.GetTurnFirstResourceConsumed();
    }
    // Linux XP2 RVA 0x29752d0
    [[nodiscard]] Simulation::Climate::Int GetCO2FootprintModifier() const { return values.GetCO2FootprintModifier(); }
    // Linux XP2 RVA 0x2975390
    [[nodiscard]] bool HaltStormFertility() const { return values.HaltStormFertility(); }
    // Linux XP2 RVA 0x2dea090
    [[nodiscard]] bool HaltFloodFertility() const { return values.HaltFloodFertility(); }
    // Linux XP2 RVA 0x29753b0
    [[nodiscard]] Simulation::Climate::Int GetFertilityRemovalChance() const {
        return values.GetFertilityRemovalChance();
    }

public:
    // XP2 declaration 0x2730ce0
    static void Construct();
    // XP2 declaration 0x2730dd0
    void Destruct();
    FixedPointT<8> GetCurrentAverageTemperature() const;
    [[nodiscard]] Simulation::Climate::Int GetTotalForestedTiles() const;
    [[nodiscard]] Simulation::Climate::Int GetCumulativeDeforestationPoints() const;
    Simulation::Climate::Int GetDeforestationType() const;
    Simulation::Climate::Int GetNextIceLossTurns() const;
    Simulation::Climate::Int GetNextSeaLevelRiseTurns() const;
};

struct ResourceModel {
    const Simulation::Climate::ClimateData& values;
    // Linux XP2 RVA 0x2a13540
    [[nodiscard]] const std::array<Simulation::Climate::Int, 4>& GetCO2ByUsageTypeList() const {
        return values.GetCO2ByUsageTypeList();
    }

public:
    // XP2 declaration 0x2730cf0
    static void Construct();
    // XP2 declaration 0x2730dc0
    void Destruct();
    Simulation::Climate::Int GetPlayerResourceConsumption(Simulation::Climate::Int player, Simulation::Climate::Int resource, bool turn) const;
    Simulation::Climate::Int GetPlayerResourceCO2Footprint(Simulation::Climate::Int player, Simulation::Climate::Int resource, bool turn) const;
    // XP2 declaration 0x2c87c60
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const;
    Simulation::Climate::Int GetPlayerRawResourceConsumption(Simulation::Climate::Int player, Simulation::Climate::Int resource, bool turn) const;
};

struct SeaLevelModel {
    const Simulation::Climate::ClimateData& values;
    // Linux XP2 RVA 0x2c87b70
    [[nodiscard]] Simulation::Climate::Int GetTilesFlooded() const { return values.GetTilesFlooded(); }
    // Linux XP2 RVA 0x2c87b80
    [[nodiscard]] Simulation::Climate::Int GetTilesSubmerged() const { return values.GetTilesSubmerged(); }
    // Linux XP2 RVA 0x29752e0
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeForLastSeaLevelEvent() const {
        return values.GetClimateChangeForLastSeaLevelEvent();
    }
    // Linux XP2 RVA 0x2975310
    [[nodiscard]] Simulation::Climate::Int GetSeverityForLastSeaLevelEvent() const {
        return values.GetSeverityForLastSeaLevelEvent();
    }

public:
    // XP2 declaration 0x2730cd0
    static void Construct();
    // XP2 declaration 0x2730de0
    void Destruct();
};

struct ClimateDataHandler : Simulation::Climate::ClimateData {
    explicit ClimateDataHandler(Simulation::ResourceClimate&);
    [[nodiscard]] Storm* EditStormByID(GameCore::StormID);
    [[nodiscard]] Drought* EditDroughtByID(Simulation::Climate::Int);
    [[nodiscard]] OneOff* EditOneOffByID(Simulation::Climate::Int);
    // Linux XP2 RVA 0x2974320
    [[nodiscard]] Simulation::Climate::ClimateData& EditValues() { return *this; }
    // Linux XP2 RVA 0x2975330
    void SetClimateChangeForLastSeaLevelEvent(Simulation::Climate::Int value) { last_sea_level_points = value; }
    // Linux XP2 RVA 0x2975360
    void SetSeverityForLastSeaLevelEvent(Simulation::Climate::Int value) { last_severity = value; }
    void ChangeTilesFlooded(Simulation::Climate::Int delta);
    void ChangeTilesSubmerged(Simulation::Climate::Int delta);

public:
    [[nodiscard]] Storm* EditStormByIndex(Simulation::Climate::Int index);
    [[nodiscard]] Storm* EditActiveStormByIndex(Simulation::Climate::Int index);
    [[nodiscard]] Drought* EditDroughtByIndex(Simulation::Climate::Int index);
    [[nodiscard]] Drought* EditActiveDroughtByIndex(Simulation::Climate::Int index);
    // XP2 declaration 0x2974280
    // XP2 declaration 0x29752b0
    void Destruct();
};

struct StormModel;

struct DroughtModel;

} // namespace GameCore::Game::Climate

namespace Simulation::Climate {

struct CoastalLowlandDataModel {
    CoastalLowlandDataModel(GameCore::Map::Improvement::Yields*, std::span<const BuildingDefinition>);
    void InitializeCoastalLowlands(std::span<const BuildingDefinition>);
    const GameCore::Map::Improvement::Yields* GetParent() const;
    const std::vector<Lowland>& GetList() const;
    std::vector<Int> flood_protection_buildings{};
    GameCore::Map::Improvement::Yields* map;
    std::vector<Lowland> lowlands{};
};

struct CoastalLowlandDataHandler : CoastalLowlandDataModel {
    using CoastalLowlandDataModel::CoastalLowlandDataModel;
    const GameCore::Map::Improvement::Yields* GetParent() const;
    GameCore::Map::Improvement::Yields* EditParent();
    std::vector<Lowland>& EditList();
};

}

namespace GameCore::Game::Climate {

struct Manager final : Simulation::Components::Component, ClimateDataHandler, Simulation::Climate::CoastalLowlandDataHandler {
    using Simulation::Components::Component::DoTurn;
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, Simulation::Components::Factory);
    static std::unique_ptr<Manager> CreateComponent(Simulation::Components::Game&, Simulation::ResourceClimate&);
    explicit Manager(Simulation::ResourceClimate& fuel, GameCore::Map::Improvement::Yields* rules = nullptr,
                     std::span<Simulation::Movement::Plot> plots = {});
    ~Manager() override;
    static void operator delete(Manager*, std::destroying_delete_t) noexcept;

    std::uint64_t archive_id;
    Simulation::Components::Game* game = nullptr;

    // Optional parallel view in dense plot order for roads and terrain.
    std::span<Simulation::Movement::Plot> movement_plots{};
    Simulation::Climate::MapEffects effects{};

    // Collections in native definition order. ResourceClimate holds the fuel joins.
    std::vector<Simulation::Climate::Level> levels{};
    std::vector<Simulation::Climate::Effect> deforestation_effects{};
    std::vector<Simulation::Climate::Event> events{};
    std::vector<Simulation::Climate::CoastalLowland> coastal_types{};
    std::set<Simulation::Climate::Int> removable_features{}, sea_resources{};
    std::vector<Simulation::Climate::Int> ever_alive{};
    std::vector<const GameCore::Player::Stats*> alive_barbarians{};
    std::function<void(Simulation::Climate::Int player, Simulation::Climate::Int amount)> report_sequestered{};
    std::vector<Simulation::Climate::Ice> ice{};
    std::set<Simulation::Climate::Int> volatile_features{};
    GameCore::Game::Climate::ClimateData* weather = nullptr;

    void Initialize(Simulation::Components::Game* parent, GameCore::Game::Climate::ClimateData* component);
    void Initialize(GameCore::Game::Climate::ClimateData* component) { Initialize(game, component); }
    void Initialize() override { Initialize(game, weather); }
    void Uninitialize() override;
    [[nodiscard]] Simulation::Climate::ClimateData& EditValues();
    void InitializeLists(Simulation::Climate::Int turn);
    void PostUnserialize(Simulation::Climate::Int turn);
    void ClearFlood(Simulation::WorkerCityID city, Simulation::Climate::Int plot);
    void ClearCoastalFlooding(Simulation::WorkerCityID city);
    void ClearCoastalFlooding(const GameCore::City::Instance*);
    void Reset();
    [[nodiscard]] StormModel GetStormModel() const;
    [[nodiscard]] DroughtModel GetDroughtModel() const;
    // Linux XP2 RVA 0x2730900
    [[nodiscard]] ClimateDataModel GetClimateModel() const { return ClimateDataModel{*this}; }
    // Linux XP2 RVA 0x2c87b90
    [[nodiscard]] AtmosphereModel GetAtmosphereModel() const { return {*this}; }
    // Linux XP2 RVA 0x2a13520
    [[nodiscard]] ResourceModel GetResourceModel() const { return {*this}; }
    // Linux XP2 RVA 0x2c87b40
    [[nodiscard]] SeaLevelModel GetSeaLevelModel() const { return {*this}; }
    // Linux XP2 RVA 0x2730cc0
    [[nodiscard]] const Simulation::Climate::ClimateData& GetValues() const { return GetClimateModel().GetValues(); }

    // Linux XP2 RVA 0x2430380
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeLevel() const {
        return GetClimateModel().GetClimateChangeLevel();
    }
    // Linux XP2 RVA 0x2974490
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeFromRealism() const {
        return GetClimateModel().GetClimateChangeFromRealism();
    }
    // Linux XP2 RVA 0x242d2e0
    [[nodiscard]] Simulation::Climate::Int GetPlayerCO2Footprint(Simulation::Climate::Int player, bool turn) const {
        return GetAtmosphereModel().GetPlayerCO2Footprint(player, turn);
    }
    // Linux XP2 RVA 0x2939330
    [[nodiscard]] Simulation::Climate::Int GetPlayerThisTurnCO2(Simulation::Climate::Int player) const {
        return GetAtmosphereModel().GetPlayerThisTurnCO2(player);
    }
    // Linux XP2 RVA 0x2939350
    [[nodiscard]] Simulation::Climate::Int GetPlayerLastTurnCO2(Simulation::Climate::Int player) const {
        return GetAtmosphereModel().GetPlayerLastTurnCO2(player);
    }
    // Linux XP2 RVA 0x2939370
    [[nodiscard]] Simulation::Climate::Int GetLastTurnWorstCO2() const {
        return GetAtmosphereModel().GetLastTurnWorstCO2();
    }
    // Linux XP2 RVA 0x2939390
    [[nodiscard]] Simulation::Climate::Int GetLastTurnAverageCO2() const {
        return GetAtmosphereModel().GetLastTurnAverageCO2();
    }
    // Linux XP2 RVA 0x2a13500
    [[nodiscard]] Simulation::Climate::Int GetTotalCO2Footprint() const {
        return GetAtmosphereModel().GetTotalCO2Footprint();
    }
    // Linux XP2 RVA 0x29746f0
    [[nodiscard]] float GetTemperatureChange() const {
        return GetAtmosphereModel().GetTemperatureChange();
    }
    // Linux XP2 RVA 0x29743f0
    [[nodiscard]] Simulation::Climate::Int GetCO2FootprintModifier() const {
        return GetAtmosphereModel().GetCO2FootprintModifier();
    }
    // Linux XP2 RVA 0x2974ab0
    [[nodiscard]] bool HaltStormFertility() const {
        return GetAtmosphereModel().HaltStormFertility();
    }
    // Linux XP2 RVA 0x2974b30
    [[nodiscard]] Simulation::Climate::Int GetFertilityRemovalChance() const {
        return GetAtmosphereModel().GetFertilityRemovalChance();
    }
    // Linux XP2 RVA 0x2974420
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeForLastSeaLevelEvent() const {
        return GetSeaLevelModel().GetClimateChangeForLastSeaLevelEvent();
    }
    // Linux XP2 RVA 0x2974520
    [[nodiscard]] Simulation::Climate::Int GetSeverityForLastSeaLevelEvent() const {
        return GetSeaLevelModel().GetSeverityForLastSeaLevelEvent();
    }
    // Linux XP2 RVA 0x2974580
    void SetClimateChangeForLastSeaLevelEvent(Simulation::Climate::Int value) {
        ClimateDataHandler::SetClimateChangeForLastSeaLevelEvent(value);
    }
    // Linux XP2 RVA 0x2974590
    void SetSeverityForLastSeaLevelEvent(Simulation::Climate::Int value) {
        ClimateDataHandler::SetSeverityForLastSeaLevelEvent(value);
    }
    // Linux XP2 RVA 0x2df1f60
    void ChangeTilesFlooded(Simulation::Climate::Int delta) { ClimateDataHandler::ChangeTilesFlooded(delta); }
    // Linux XP2 RVA 0x2df1f80
    void ChangeTilesSubmerged(Simulation::Climate::Int delta) { ClimateDataHandler::ChangeTilesSubmerged(delta); }

    void SequesterCarbon(Simulation::Climate::Int player, Simulation::Climate::Int amount, bool major);
    [[nodiscard]] Simulation::Climate::Int GetFloodBarrierCostMultiplier(const GameCore::Map::Improvement::Yields&, Simulation::WorkerCityID,
        Simulation::Climate::Int per_tile, Simulation::Climate::Int per_sea_level) const;
    [[nodiscard]] Simulation::Climate::Int GetCurrentTurnDeforestationPoints();
    void DoTurn(Simulation::Climate::Int turn, std::span<const Simulation::Climate::Int> alive_majors, Simulation::Climate::Int setting);

    void AddIce(Simulation::Climate::Int plot, Simulation::Climate::Int event);
    [[nodiscard]] Simulation::Climate::Int GetIceLossEvent(Simulation::Climate::Int plot) const;
    void MeltIce(Simulation::Climate::Int event);
    [[nodiscard]] const Simulation::Climate::Lowland* GetCoastalLowLand(Simulation::Climate::Int plot) const;
    [[nodiscard]] Simulation::Climate::Lowland* EditCoastalLowLand(Simulation::Climate::Int plot);
    [[nodiscard]] Simulation::Climate::Int GetCoastalLowlandType(Simulation::Climate::Int plot) const;
    [[nodiscard]] bool IsFlooded(Simulation::Climate::Int plot) const;
    [[nodiscard]] bool IsSubmerged(Simulation::Climate::Int plot) const;
    void OnPlotCityOwnershipChanged(Simulation::PlotCoord location, Simulation::WorkerCityID current, Simulation::WorkerCityID previous);
    [[nodiscard]] bool IsProtected(Simulation::Climate::Int plot) const;
    void GetProtectedPlots(std::vector<Simulation::Climate::Int>& out, Simulation::WorkerCityID, Simulation::Climate::Int type = -1) const;
    [[nodiscard]] bool HasFloodProtection(Simulation::WorkerCityID, Simulation::Climate::Int* building = nullptr, Simulation::Climate::Int* progress = nullptr) const;
    [[nodiscard]] bool HasFloodProtectionAt(Simulation::WorkerCityID, Simulation::PlotCoord, Simulation::Climate::Int* building = nullptr,
                                            Simulation::Climate::Int* progress = nullptr) const;
    [[nodiscard]] Simulation::Climate::Int GetCoastalLowlandIndex(Simulation::Climate::Hash index_or_hash) const;
    void AddCoastalLowland(Simulation::Climate::Int plot, Simulation::Climate::Hash index_or_hash);
    void SetFlooded(Simulation::Climate::Int plot, bool value);
    void SetProtected(Simulation::Climate::Int plot, bool value);
    void SetSubmerged(Simulation::Climate::Int plot, bool value);
    void FloodTile(Simulation::Climate::Int plot);
    void SubmergeTile(Simulation::Climate::Int plot);
    void FloodCoast(Simulation::Climate::Int type, Simulation::Climate::Int event = -1);
    void SubmergeCoast(Simulation::Climate::Int type, Simulation::Climate::Int event = -1);
    // False leaves unsupported event operators for the caller.
    bool TriggerEvent(const Simulation::World::PossibleEvent& event);

public:
    // XP2 declaration 0x296b120
    bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x29719e0
    String::Basic GetDirectionString(GameCore::DirectionTypes eDirection);
};

} // namespace GameCore::Game::Climate
