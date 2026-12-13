#pragma once

#include "c6/game_components.hpp"
#include "c6/growth.hpp"
#include "c6/movement.hpp"
#include "c6/river_info.hpp"
#include "c6/unit_activation.hpp"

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

namespace c6 { struct BuildingDefinition; enum class BuildingEvent : std::uint32_t; }
namespace c6::terrain { struct Builder; }
namespace c6::trade { struct Manager; }
namespace c6::initialization { struct StartingUnit; }
namespace c6::skip_turn { struct Manager; }
namespace c6::stats { struct Stats; }
namespace c6::plot_yield { struct Rules; }

namespace c6::weather { struct Manager; }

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
    Hash hash = 0;
};

[[nodiscard]] Int CoastalLowlandTypeIndex(std::span<const CoastalLowland> definitions, Hash key);

struct Lowland {
    Int type, plot;
    bool flooded = false, submerged = false, protected_from_flooding = false;
    Int original_terrain = -1;
    plot_views::RiverInfo original_rivers{};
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
    terrain::Builder* terrain = nullptr;
    trade::Manager* trade = nullptr;
    std::function<skip_turn::Manager&(initialization::StartingUnit&)> operations{};
    std::function<void(Int operation, skip_turn::Manager&)> abort_mission{};
    std::function<void(PlotCoord, Int type, LowlandChange)> report_lowland{};
    std::function<void(Int player, PlotCoord, Int type, Int event)> flood_notification{};
    std::function<void(Int player)> report_flood{};
    std::function<void(WorkerCityID)> report_protected{};
    std::function<void(BuildingEvent, WorkerCityID, Int building, PlotCoord site,
                       PlotCoord tile, Int percent)> report_coastal{};
};

struct ClimateData {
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

    void Initialize(weather::Manager*);
    void InitializeLists(weather::Manager*, Int turn);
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
    [[nodiscard]] Int GetCO2FootprintModifier() const;
    [[nodiscard]] Int GetTotalForestedTiles() const;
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
};

// Non-owning model views share the manager's single set of climate values.
struct ClimateDataModel {
    const ClimateData& values;
    // Linux XP2 RVA 0x2730910
    [[nodiscard]] const ClimateData& GetValues() const { return values; }
    // Linux XP2 RVA 0x243d5d0
    [[nodiscard]] Int GetClimateChangeLevel() const { return values.GetClimateChangeLevel(); }
    // Linux XP2 RVA 0x2975300
    [[nodiscard]] Int GetClimateChangeFromRealism() const {
        return values.GetClimateChangeFromRealism();
    }

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ClimateDataModel
public:
    // XP2 declaration 0x273a880
    ~ClimateDataModel();
    // XP2 declaration 0x2730d30
    ClimateDataModel();
    // XP2 declaration 0x2c87e20
    int GetClimateChangeFromTemperature() const;
protected:
    // XP2 declaration 0x2975250  stock constructor
    ClimateDataModel(FAutoArchive & kParentArchive);
#endif // XP2 scaffold
};

struct AtmosphereModel {
    const ClimateData& values;
    // Linux XP2 RVA 0x243d090
    [[nodiscard]] Int GetPlayerCO2Footprint(Int player, bool turn) const {
        return values.GetPlayerCO2Footprint(player, turn);
    }
    // Linux XP2 RVA 0x2939640
    [[nodiscard]] Int GetPlayerThisTurnCO2(Int player) const {
        return values.GetPlayerThisTurnCO2(player);
    }
    // Linux XP2 RVA 0x2939670
    [[nodiscard]] Int GetPlayerLastTurnCO2(Int player) const {
        return values.GetPlayerLastTurnCO2(player);
    }
    // Linux XP2 RVA 0x29396a0
    [[nodiscard]] Int GetLastTurnWorstCO2() const { return values.GetLastTurnWorstCO2(); }
    // Linux XP2 RVA 0x29396c0
    [[nodiscard]] Int GetLastTurnAverageCO2() const { return values.GetLastTurnAverageCO2(); }
    // Linux XP2 RVA 0x2a13b60
    [[nodiscard]] Int GetTotalCO2Footprint() const { return values.GetTotalCO2Footprint(); }
    // Linux XP2 RVA 0x29744a0
    [[nodiscard]] float GetTemperatureChange() const { return values.GetTemperatureChange(); }
    // Linux XP2 RVA 0x29743a0
    [[nodiscard]] Int GetTurnFirstResourceConsumed() const {
        return values.GetTurnFirstResourceConsumed();
    }
    // Linux XP2 RVA 0x29752d0
    [[nodiscard]] Int GetCO2FootprintModifier() const { return values.GetCO2FootprintModifier(); }
    // Linux XP2 RVA 0x2975390
    [[nodiscard]] bool HaltStormFertility() const { return values.HaltStormFertility(); }
    // Linux XP2 RVA 0x2dea090
    [[nodiscard]] bool HaltFloodFertility() const { return values.HaltFloodFertility(); }
    // Linux XP2 RVA 0x29753b0
    [[nodiscard]] Int GetFertilityRemovalChance() const {
        return values.GetFertilityRemovalChance();
    }

#if 0 // XP2 scaffold
// GameCore::Game::Climate::AtmosphereModel
public:
    // XP2 declaration 0x2730dd0
    ~AtmosphereModel();
    // XP2 declaration 0x2c87bc0
    GameCore::FixedPoint GetCurrentAverageTemperature() const;
    // XP2 declaration 0x2c87be0
    int GetTotalForestedTiles() const;
    // XP2 declaration 0x2c87bf0
    int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x2c87c00
    GameCore::DeforestationTypes GetDeforestationType() const;
    // XP2 declaration 0x2c87c10
    int GetNextIceLossTurns() const;
    // XP2 declaration 0x2c87c20
    int GetNextSeaLevelRiseTurns() const;
protected:
    // XP2 declaration 0x2730ce0
    AtmosphereModel();
    // No separate body
    AtmosphereModel(FAutoArchive &);
#endif // XP2 scaffold
};

struct ResourceModel {
    const ClimateData& values;
    // Linux XP2 RVA 0x2a13540
    [[nodiscard]] const std::array<Int, 4>& GetCO2ByUsageTypeList() const {
        return values.GetCO2ByUsageTypeList();
    }

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ResourceModel
public:
    // XP2 declaration 0x2730dc0
    ~ResourceModel();
    // XP2 declaration 0x2c87c30
    int GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2cb7330
    int GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2c87c50
    int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // No separate body
    const GameCore::Game::Climate::ResourceConsumedList & GetResourceConsumedList() const;
    // XP2 declaration 0x2c87c60
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const;
    // No separate body
    const GameCore::Game::Climate::CarbonSequesteredList & GetCarbonSequesteredList() const;
protected:
    // XP2 declaration 0x2730cf0
    ResourceModel();
    // No separate body
    ResourceModel(FAutoArchive &);
#endif // XP2 scaffold
};

struct SeaLevelModel {
    const ClimateData& values;
    // Linux XP2 RVA 0x2c87b70
    [[nodiscard]] Int GetTilesFlooded() const { return values.GetTilesFlooded(); }
    // Linux XP2 RVA 0x2c87b80
    [[nodiscard]] Int GetTilesSubmerged() const { return values.GetTilesSubmerged(); }
    // Linux XP2 RVA 0x29752e0
    [[nodiscard]] Int GetClimateChangeForLastSeaLevelEvent() const {
        return values.GetClimateChangeForLastSeaLevelEvent();
    }
    // Linux XP2 RVA 0x2975310
    [[nodiscard]] Int GetSeverityForLastSeaLevelEvent() const {
        return values.GetSeverityForLastSeaLevelEvent();
    }

#if 0 // XP2 scaffold
// GameCore::Game::Climate::SeaLevelModel
public:
    // XP2 declaration 0x2730de0
    ~SeaLevelModel();
protected:
    // XP2 declaration 0x2730cd0
    SeaLevelModel();
    // No separate body
    SeaLevelModel(FAutoArchive &);
#endif // XP2 scaffold
};

struct ClimateDataHandler {
    ClimateData& values;
    // Linux XP2 RVA 0x2974320
    [[nodiscard]] ClimateData& EditValues() { return values; }
    // Linux XP2 RVA 0x2975330
    void SetClimateChangeForLastSeaLevelEvent(Int value) { values.last_sea_level_points = value; }
    // Linux XP2 RVA 0x2975360
    void SetSeverityForLastSeaLevelEvent(Int value) { values.last_severity = value; }
    void ChangeTilesFlooded(Int delta);
    void ChangeTilesSubmerged(Int delta);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Climate::ClimateDataHandler
public:
    // XP2 declaration 0x2974280
    // XP2 declaration 0x29752b0
    ~ClimateDataHandler();
    // XP2 declaration 0x2974190  stock constructor
    ClimateDataHandler(FAutoArchive & kParentArchive);
    // XP2 declaration 0x296a9a0
    GameCore::Game::Climate::Storm * EditStormByIndex(int iStormIndex);
    // XP2 declaration 0x296aa00
    GameCore::Game::Climate::Storm * EditActiveStormByIndex(int iStormIndex);
    // XP2 declaration 0x296aa60  stock game-access
    GameCore::Game::Climate::Storm * EditStormByID(const GameCore::StormID kID);
    // XP2 declaration 0x296ab80
    GameCore::Game::Climate::Drought * EditDroughtByIndex(int iDroughtIndex);
    // XP2 declaration 0x296abe0
    GameCore::Game::Climate::Drought * EditActiveDroughtByIndex(int iDroughtIndex);
    // XP2 declaration 0x296ac40  stock game-access
    GameCore::Game::Climate::Drought * EditDroughtByID(const GameCore::DroughtID kID);
    // XP2 declaration 0x296ad60  stock game-access
    GameCore::Game::Climate::OneOff * EditOneOffByID(const GameCore::OneOffID kID);
#endif // XP2 scaffold
};

struct StormModel;
struct DroughtModel;

struct Manager final : components::Component, ClimateData {
    static const Manager* Get(const components::Game&);
    static Manager* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<Manager> CreateComponent(components::Game&, ResourceClimate&);
    explicit Manager(ResourceClimate& fuel, plot_yield::Rules* rules = nullptr,
                     std::span<movement::Plot> plots = {});
    ~Manager() override;
    static void operator delete(Manager*, std::destroying_delete_t) noexcept;

    std::uint64_t archive_id;
    components::Game* game = nullptr;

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
    std::vector<Int> ever_alive{};
    std::vector<const stats::Stats*> alive_barbarians{};
    std::function<void(Int player, Int amount)> report_sequestered{};
    std::vector<Lowland> lowlands{};
    std::vector<Int> flood_protection_buildings{};
    std::vector<Ice> ice{};
    std::set<Int> volatile_features{};
    weather::Manager* weather = nullptr;

    void Initialize(components::Game* parent, weather::Manager* component);
    void Initialize(weather::Manager* component) { Initialize(game, component); }
    void Initialize() override { Initialize(game, weather); }
    void Uninitialize() override;
    [[nodiscard]] ClimateData& EditValues();
    void InitializeLists(Int turn);
    void Reset();
    [[nodiscard]] StormModel GetStormModel() const;
    [[nodiscard]] DroughtModel GetDroughtModel() const;
    // Linux XP2 RVA 0x2730900
    [[nodiscard]] ClimateDataModel GetClimateModel() const { return {*this}; }
    // Linux XP2 RVA 0x2c87b90
    [[nodiscard]] AtmosphereModel GetAtmosphereModel() const { return {*this}; }
    // Linux XP2 RVA 0x2a13520
    [[nodiscard]] ResourceModel GetResourceModel() const { return {*this}; }
    // Linux XP2 RVA 0x2c87b40
    [[nodiscard]] SeaLevelModel GetSeaLevelModel() const { return {*this}; }
    // Linux XP2 RVA 0x2730cc0
    [[nodiscard]] const ClimateData& GetValues() const { return GetClimateModel().GetValues(); }

    // Linux XP2 RVA 0x2430380
    [[nodiscard]] Int GetClimateChangeLevel() const {
        return GetClimateModel().GetClimateChangeLevel();
    }
    // Linux XP2 RVA 0x2974490
    [[nodiscard]] Int GetClimateChangeFromRealism() const {
        return GetClimateModel().GetClimateChangeFromRealism();
    }
    // Linux XP2 RVA 0x242d2e0
    [[nodiscard]] Int GetPlayerCO2Footprint(Int player, bool turn) const {
        return GetAtmosphereModel().GetPlayerCO2Footprint(player, turn);
    }
    // Linux XP2 RVA 0x2939330
    [[nodiscard]] Int GetPlayerThisTurnCO2(Int player) const {
        return GetAtmosphereModel().GetPlayerThisTurnCO2(player);
    }
    // Linux XP2 RVA 0x2939350
    [[nodiscard]] Int GetPlayerLastTurnCO2(Int player) const {
        return GetAtmosphereModel().GetPlayerLastTurnCO2(player);
    }
    // Linux XP2 RVA 0x2939370
    [[nodiscard]] Int GetLastTurnWorstCO2() const {
        return GetAtmosphereModel().GetLastTurnWorstCO2();
    }
    // Linux XP2 RVA 0x2939390
    [[nodiscard]] Int GetLastTurnAverageCO2() const {
        return GetAtmosphereModel().GetLastTurnAverageCO2();
    }
    // Linux XP2 RVA 0x2a13500
    [[nodiscard]] Int GetTotalCO2Footprint() const {
        return GetAtmosphereModel().GetTotalCO2Footprint();
    }
    // Linux XP2 RVA 0x29746f0
    [[nodiscard]] float GetTemperatureChange() const {
        return GetAtmosphereModel().GetTemperatureChange();
    }
    // Linux XP2 RVA 0x29743f0
    [[nodiscard]] Int GetCO2FootprintModifier() const {
        return GetAtmosphereModel().GetCO2FootprintModifier();
    }
    // Linux XP2 RVA 0x2974ab0
    [[nodiscard]] bool HaltStormFertility() const {
        return GetAtmosphereModel().HaltStormFertility();
    }
    // Linux XP2 RVA 0x2974b30
    [[nodiscard]] Int GetFertilityRemovalChance() const {
        return GetAtmosphereModel().GetFertilityRemovalChance();
    }
    // Linux XP2 RVA 0x2974420
    [[nodiscard]] Int GetClimateChangeForLastSeaLevelEvent() const {
        return GetSeaLevelModel().GetClimateChangeForLastSeaLevelEvent();
    }
    // Linux XP2 RVA 0x2974520
    [[nodiscard]] Int GetSeverityForLastSeaLevelEvent() const {
        return GetSeaLevelModel().GetSeverityForLastSeaLevelEvent();
    }
    // Linux XP2 RVA 0x2974580
    void SetClimateChangeForLastSeaLevelEvent(Int value) {
        ClimateDataHandler{*this}.SetClimateChangeForLastSeaLevelEvent(value);
    }
    // Linux XP2 RVA 0x2974590
    void SetSeverityForLastSeaLevelEvent(Int value) {
        ClimateDataHandler{*this}.SetSeverityForLastSeaLevelEvent(value);
    }
    // Linux XP2 RVA 0x2df1f60
    void ChangeTilesFlooded(Int delta) { ClimateDataHandler{*this}.ChangeTilesFlooded(delta); }
    // Linux XP2 RVA 0x2df1f80
    void ChangeTilesSubmerged(Int delta) { ClimateDataHandler{*this}.ChangeTilesSubmerged(delta); }

    void SequesterCarbon(Int player, Int amount, bool major);
    [[nodiscard]] Int GetFloodBarrierCostMultiplier(const plot_yield::Rules&, WorkerCityID,
        Int per_tile, Int per_sea_level) const;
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
    void InitializeCoastalLowlands(std::span<const BuildingDefinition>);
    void OnPlotCityOwnershipChanged(PlotCoord location, WorkerCityID current, WorkerCityID previous);
    [[nodiscard]] bool IsProtected(Int plot) const;
    void GetProtectedPlots(std::vector<Int>& out, WorkerCityID, Int type = -1) const;
    [[nodiscard]] bool HasFloodProtection(WorkerCityID, Int* building = nullptr, Int* progress = nullptr) const;
    [[nodiscard]] bool HasFloodProtectionAt(WorkerCityID, PlotCoord, Int* building = nullptr,
                                            Int* progress = nullptr) const;
    [[nodiscard]] Int GetCoastalLowlandIndex(Hash index_or_hash) const;
    void AddCoastalLowland(Int plot, Hash index_or_hash);
    void SetFlooded(Int plot, bool value);
    void SetProtected(Int plot, bool value);
    void SetSubmerged(Int plot, bool value);
    void FloodTile(Int plot);
    void SubmergeTile(Int plot);
    void FloodCoast(Int type, Int event = -1);
    void SubmergeCoast(Int type, Int event = -1);
    // False leaves unsupported event operators for the caller.
    bool TriggerEvent(const world::PossibleEvent& event);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Climate::Manager
public:
    // No separate body
    Manager(const GameCore::Game::Climate::Manager &);
    // No separate body
    GameCore::Game::Climate::Manager & operator=(const GameCore::Game::Climate::Manager &);
    // XP2 declaration 0x296b120
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);  // virtual slot 7
    // No separate body
    const GameCore::Game::Instance & GetParent() const;
    // No separate body
    GameCore::Game::Instance & EditParent();
    // No separate body
    int GetClimateChangeFromTemperature() const;
    // No separate body
    int GetTilesFlooded() const;
    // No separate body
    int GetTilesSubmerged() const;
    // No separate body
    int GetTotalForestedTiles() const;
    // No separate body
    int GetTurnFirstResourceConsumed() const;
    // No separate body
    int GetCumulativeDeforestationPoints() const;
    // No separate body
    GameCore::DeforestationTypes GetDeforestationType() const;
    // No separate body
    int GetNextIceLossTurns() const;
    // No separate body
    int GetNextSeaLevelRiseTurns() const;
    // No separate body
    bool HaltFloodFertility() const;
    // No separate body
    int GetPlayerResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const;
    // No separate body
    int GetPlayerRawResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const;
    // No separate body
    int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const;
    // No separate body
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes) const;
    // XP2 declaration 0x29718e0
    bool IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x29719e0
    String::Basic GetDirectionString(GameCore::DirectionTypes eDirection);
private:
    // XP2 declaration 0x2967930
    void PostUnserialize();
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Terrain::CoastalLowlandDataHandler
public:
    // XP2 declaration 0x2df1f50
    const c6::climate::Manager::HandlerParentType & GetParent() const;
    // XP2 declaration 0x2df1f70  stock game-access
    c6::climate::Manager::HandlerParentType & EditParent();
    // XP2 declaration 0x2df22f0
    Manager(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive);
    // XP2 declaration 0x2defe80
    void ClearCoastalFlooding(const GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2df2660
    GameCore::Map::Terrain::CoastalLowlandList & EditList();
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Terrain::CoastalLowlandDataModel
public:
    // XP2 declaration 0x2817900
    ~Manager();
    // XP2 declaration 0x2dedbd0
    Manager(c6::climate::Manager::ParentType * pkParent);
    // XP2 declaration 0x2df1ec0
    const c6::climate::Manager::ParentType & GetParent() const;
    // No separate body
    c6::climate::Manager::ParentType & EditParent();
    // XP2 declaration 0x2df2700
    const GameCore::Map::Terrain::CoastalLowlandList & GetList() const;
protected:
    // XP2 declaration 0x2dedcd0
    Manager(c6::climate::Manager::ParentType * pkParent, FAutoArchive & kParentArchive);
#endif // XP2 scaffold
};

} // namespace c6::climate
