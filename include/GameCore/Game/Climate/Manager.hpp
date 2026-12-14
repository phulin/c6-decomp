#pragma once

#include "GameCore/StormID.hpp"
#include "FAutoArchive.hpp"
#include "FixedPointT.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Unit/Movement.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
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
namespace GameCore::Map::Improvement { struct Builder; struct Yields; }

namespace GameCore::Game::Climate {

struct ClimateData;

struct Storm;

struct Drought;

struct OneOff;

} // namespace GameCore::Game::Climate

namespace Simulation::Weather {
struct Context;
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

} // namespace Simulation::Climate

namespace GameCore::Game::Climate {

struct ClimateData {
private:
    // Standalone models have no external resource owner.
    std::unique_ptr<Simulation::ResourceClimate> owned_resources;

public:
    ClimateData();
    Simulation::Weather::Context* weather = nullptr;
    explicit ClimateData(Simulation::ResourceClimate&);
    ClimateData(Simulation::ResourceClimate&, FAutoArchive& parent);
    ~ClimateData();
    ClimateData(const ClimateData&) = delete;
    ClimateData& operator=(const ClimateData&) = delete;

    Simulation::ResourceClimate& resources;
    std::optional<Simulation::Climate::Int> co2_per_degree{};
    std::map<Simulation::Climate::Int, Simulation::Climate::Int> realism_points{};
    Simulation::Climate::Int realism = -1;
    std::vector<Simulation::Climate::Int> ever_alive_majors{};
    std::vector<Simulation::Climate::Carbon> sequestered{};
    std::array<Simulation::Climate::Int, 64> this_co2{}, last_co2{};
    Simulation::Climate::Int worst_last_co2 = 0, average_last_co2 = 0;
    Simulation::Climate::Int forested_tiles = -1, first_resource_turn = -1, cumulative_points = 0;
    Simulation::Climate::Int co2_modifier = 0, deforestation_type = -1;
    Simulation::Climate::Int next_ice_loss_turns = -1, next_sea_level_turns = -1;
    Simulation::Climate::Int last_sea_level_points = -1, last_severity = 0;
    bool halt_flood_fertility = false, halt_storm_fertility = false;
    Simulation::Climate::Int fertility_removal_chance = 0;
    Simulation::Climate::Int tiles_flooded = 0, tiles_submerged = 0;
    std::vector<GameCore::Game::Climate::Storm> storms;
    std::vector<GameCore::StormID> active_storms;
    std::vector<GameCore::Game::Climate::Drought> droughts;
    std::vector<Simulation::Climate::Int> active_droughts;
    std::vector<GameCore::Game::Climate::OneOff> one_offs;
    std::vector<Simulation::Climate::Int> active_one_offs;
    std::vector<Simulation::Weather::Pending> pending;
    // Resolved map configuration override and MapTemperature definition value.
    std::optional<float> starting_temperature_average{}, map_temperature_average{};

    [[nodiscard]] const Storm* GetStormByID(GameCore::StormID id) const;
    [[nodiscard]] const Drought* GetDroughtByID(int id) const;
    [[nodiscard]] const OneOff* GetOneOffByID(int id) const;
    [[nodiscard]] const Storm* GetStormByIndex(int index) const;
    [[nodiscard]] const Drought* GetDroughtByIndex(int index) const;
    [[nodiscard]] const OneOff* GetOneOffByIndex(int index) const;
    [[nodiscard]] const Storm* GetActiveStormByIndex(int index) const;
    [[nodiscard]] const Drought* GetActiveDroughtByIndex(int index) const;
    [[nodiscard]] int GetNumStorms() const;
    [[nodiscard]] int GetNumStorms(int type, int severity) const;
    [[nodiscard]] int GetNumDroughts() const;
    [[nodiscard]] int GetNumDroughts(int type, int severity) const;
    [[nodiscard]] int GetNumActiveStorms() const;
    [[nodiscard]] int GetNumActiveStorms(int type, int severity) const;
    [[nodiscard]] int GetNumActiveDroughts() const;
    [[nodiscard]] int GetNumActiveDroughts(int type, int severity) const;
    [[nodiscard]] GameCore::StormID GetFirstActiveStorm() const;
    [[nodiscard]] GameCore::StormID GetNextActiveStorm(GameCore::StormID id) const;
    [[nodiscard]] int GetFirstActiveDrought() const;
    [[nodiscard]] int GetNextActiveDrought(int id) const;
    [[nodiscard]] bool IsDroughtActive(int id) const;
    [[nodiscard]] bool HaveActiveStorm() const;
    [[nodiscard]] bool HaveActiveDrought() const;

    unsigned int GetDroughtPlots(GameCore::DroughtID id, PlotIndexVector& plots) const;
    unsigned int GetDroughtPlots(const Drought& site, PlotIndexVector& plots) const;
    const Simulation::Weather::Context& Weather() const;
    void Initialize(Simulation::Weather::Context*);
    void InitializeLists(Simulation::Weather::Context*, Simulation::Climate::Int turn);
    [[nodiscard]] Simulation::Climate::Int GetPlayerCarbonSequestered(Simulation::Climate::Int player) const;
    [[nodiscard]] Simulation::Climate::Int GetPlayerResourceConsumption(Simulation::Climate::Int player, Simulation::Climate::Int resource, bool turn) const;
    [[nodiscard]] Simulation::Climate::Int GetPlayerRawResourceConsumption(Simulation::Climate::Int player, Simulation::Climate::Int resource, bool turn) const;
    [[nodiscard]] Simulation::Climate::Int GetPlayerResourceCO2Footprint(Simulation::Climate::Int player, Simulation::Climate::Int resource, bool turn) const;
    [[nodiscard]] Simulation::Climate::Int GetPlayerCO2Footprint(Simulation::Climate::Int player, bool turn) const;
    [[nodiscard]] Simulation::Climate::Int GetPlayerThisTurnCO2(Simulation::Climate::Int player) const;
    [[nodiscard]] Simulation::Climate::Int GetPlayerLastTurnCO2(Simulation::Climate::Int player) const;
    [[nodiscard]] Simulation::Climate::Int GetLastTurnWorstCO2() const;
    [[nodiscard]] Simulation::Climate::Int GetLastTurnAverageCO2() const;
    [[nodiscard]] Simulation::Climate::Int GetTotalCO2Footprint() const;
    FixedPointT<8> GetCurrentAverageTemperature() const;
    Simulation::Climate::Int GetDeforestationType() const;
    Simulation::Climate::Int GetNextIceLossTurns() const;
    Simulation::Climate::Int GetNextSeaLevelRiseTurns() const;
    [[nodiscard]] float GetTemperatureChange() const;
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeFromTemperature() const;
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeFromRealism() const;
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeLevel() const;
    [[nodiscard]] Simulation::Climate::Int GetCO2FootprintModifier() const;
    [[nodiscard]] Simulation::Climate::Int GetTotalForestedTiles() const;
    [[nodiscard]] Simulation::Climate::Int GetCumulativeDeforestationPoints() const;
    // Linux XP2 RVA 0x2c87e30
    [[nodiscard]] Simulation::Climate::Int GetTilesFlooded() const { return tiles_flooded; }
    // Linux XP2 RVA 0x2c87e40
    [[nodiscard]] Simulation::Climate::Int GetTilesSubmerged() const { return tiles_submerged; }
    // Linux XP2 RVA 0x29752c0
    [[nodiscard]] Simulation::Climate::Int GetTurnFirstResourceConsumed() const { return first_resource_turn; }
    // Linux XP2 RVA 0x29752f0
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeForLastSeaLevelEvent() const { return last_sea_level_points; }
    // Linux XP2 RVA 0x2975320
    [[nodiscard]] Simulation::Climate::Int GetSeverityForLastSeaLevelEvent() const { return last_severity; }
    // Linux XP2 RVA 0x29753a0
    [[nodiscard]] bool HaltStormFertility() const { return halt_storm_fertility; }
    // Linux XP2 RVA 0x2dea550
    [[nodiscard]] bool HaltFloodFertility() const { return halt_flood_fertility; }
    // Linux XP2 RVA 0x29753c0
    [[nodiscard]] Simulation::Climate::Int GetFertilityRemovalChance() const { return fertility_removal_chance; }
    // Linux XP2 RVA 0x2a13b70
    [[nodiscard]] const std::array<Simulation::Climate::Int, 4>& GetCO2ByUsageTypeList() const {
        return resources.co2_by_usage;
    }

private:
    FAutoArchive* parent_archive = nullptr;
};

struct AtmosphereModel : protected virtual ClimateData {
protected:
    AtmosphereModel();

public:
    ~AtmosphereModel();
    // Linux XP2 RVA 0x243d090
    [[nodiscard]] Simulation::Climate::Int GetPlayerCO2Footprint(Simulation::Climate::Int player, bool turn) const {
        return ClimateData::GetPlayerCO2Footprint(player, turn);
    }
    // Linux XP2 RVA 0x2939640
    [[nodiscard]] Simulation::Climate::Int GetPlayerThisTurnCO2(Simulation::Climate::Int player) const {
        return ClimateData::GetPlayerThisTurnCO2(player);
    }
    // Linux XP2 RVA 0x2939670
    [[nodiscard]] Simulation::Climate::Int GetPlayerLastTurnCO2(Simulation::Climate::Int player) const {
        return ClimateData::GetPlayerLastTurnCO2(player);
    }
    // Linux XP2 RVA 0x29396a0
    [[nodiscard]] Simulation::Climate::Int GetLastTurnWorstCO2() const { return ClimateData::GetLastTurnWorstCO2(); }
    // Linux XP2 RVA 0x29396c0
    [[nodiscard]] Simulation::Climate::Int GetLastTurnAverageCO2() const { return ClimateData::GetLastTurnAverageCO2(); }
    // Linux XP2 RVA 0x2a13b60
    [[nodiscard]] Simulation::Climate::Int GetTotalCO2Footprint() const { return ClimateData::GetTotalCO2Footprint(); }
    // Linux XP2 RVA 0x29744a0
    [[nodiscard]] float GetTemperatureChange() const { return ClimateData::GetTemperatureChange(); }
    // Linux XP2 RVA 0x29743a0
    [[nodiscard]] Simulation::Climate::Int GetTurnFirstResourceConsumed() const {
        return ClimateData::GetTurnFirstResourceConsumed();
    }
    // Linux XP2 RVA 0x29752d0
    [[nodiscard]] Simulation::Climate::Int GetCO2FootprintModifier() const { return ClimateData::GetCO2FootprintModifier(); }
    // Linux XP2 RVA 0x2975390
    [[nodiscard]] bool HaltStormFertility() const { return ClimateData::HaltStormFertility(); }
    // Linux XP2 RVA 0x2dea090
    [[nodiscard]] bool HaltFloodFertility() const { return ClimateData::HaltFloodFertility(); }
    // Linux XP2 RVA 0x29753b0
    [[nodiscard]] Simulation::Climate::Int GetFertilityRemovalChance() const {
        return ClimateData::GetFertilityRemovalChance();
    }

    FixedPointT<8> GetCurrentAverageTemperature() const;
    [[nodiscard]] Simulation::Climate::Int GetTotalForestedTiles() const;
    [[nodiscard]] Simulation::Climate::Int GetCumulativeDeforestationPoints() const;
    Simulation::Climate::Int GetDeforestationType() const;
    Simulation::Climate::Int GetNextIceLossTurns() const;
    Simulation::Climate::Int GetNextSeaLevelRiseTurns() const;
};

struct ResourceModel : protected virtual ClimateData {
protected:
    ResourceModel();

public:
    ~ResourceModel();
    // Linux XP2 RVA 0x2a13540
    [[nodiscard]] const std::array<Simulation::Climate::Int, 4>& GetCO2ByUsageTypeList() const {
        return ClimateData::GetCO2ByUsageTypeList();
    }

    Simulation::Climate::Int GetPlayerResourceConsumption(Simulation::Climate::Int player, Simulation::Climate::Int resource, bool turn) const;
    Simulation::Climate::Int GetPlayerResourceCO2Footprint(Simulation::Climate::Int player, Simulation::Climate::Int resource, bool turn) const;
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const;
    Simulation::Climate::Int GetPlayerRawResourceConsumption(Simulation::Climate::Int player, Simulation::Climate::Int resource, bool turn) const;
};

struct SeaLevelModel : protected virtual ClimateData {
protected:
    SeaLevelModel();

public:
    ~SeaLevelModel();
    // Linux XP2 RVA 0x2c87b70
    [[nodiscard]] Simulation::Climate::Int GetTilesFlooded() const { return ClimateData::GetTilesFlooded(); }
    // Linux XP2 RVA 0x2c87b80
    [[nodiscard]] Simulation::Climate::Int GetTilesSubmerged() const { return ClimateData::GetTilesSubmerged(); }
    // Linux XP2 RVA 0x29752e0
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeForLastSeaLevelEvent() const {
        return ClimateData::GetClimateChangeForLastSeaLevelEvent();
    }
    // Linux XP2 RVA 0x2975310
    [[nodiscard]] Simulation::Climate::Int GetSeverityForLastSeaLevelEvent() const {
        return ClimateData::GetSeverityForLastSeaLevelEvent();
    }

};

struct StormModel : protected virtual ClimateData {
protected:
    StormModel();

public:
    ~StormModel();
    [[nodiscard]] const Storm* GetStormByID(GameCore::StormID id) const;
    [[nodiscard]] bool HaveActiveStorm() const;
    [[nodiscard]] const Storm* GetActiveStormAtPlot(Simulation::Climate::Int plot) const;
    [[nodiscard]] GameCore::StormID GetFirstActiveStorm() const;
    Simulation::Climate::Int GetStormPlots(GameCore::StormID id, std::vector<Simulation::Climate::Int>& out) const;
    [[nodiscard]] std::vector<Simulation::Climate::Int> GetStormPlots(const Storm& site) const;
    [[nodiscard]] Simulation::Climate::Int GetPreviousStormDistanceFromPlot(Simulation::Climate::Int plot) const;
    [[nodiscard]] bool IsStormRevealed(const Storm& site, Simulation::Climate::Int player) const;
    [[nodiscard]] bool HasHexSufferedStorm(Simulation::Climate::Int plot) const;

    int GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    Simulation::Climate::Int GetNumStorms() const;
    int GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    Simulation::Climate::Int GetNumActiveStorms() const;
    Simulation::Climate::Int GetActiveStormTypeAtPlot(Simulation::Climate::Int plot) const;
    Simulation::Climate::Int GetActiveStormIDAtPlot(Simulation::Climate::Int plot) const;
    GameCore::StormID GetNextActiveStorm(const GameCore::StormID kID) const;
    bool IsStormRevealed(Simulation::Climate::Int id, Simulation::Climate::Int player) const;
    const Storm* GetActiveStormByIndex(Simulation::Climate::Int index) const;
    const Storm* GetStormByIndex(Simulation::Climate::Int index) const;
};

struct DroughtModel : protected virtual ClimateData {
protected:
    DroughtModel();

public:
    ~DroughtModel();
    [[nodiscard]] const Drought* GetDroughtByID(Simulation::Climate::Int id) const;
    [[nodiscard]] bool HaveActiveDrought() const;
    [[nodiscard]] Simulation::Climate::Int GetActiveDroughtTypeAtPlot(Simulation::Climate::Int plot) const;
    [[nodiscard]] Simulation::Climate::Int GetPreviousDroughtDistanceFromPlot(Simulation::Climate::Int plot) const;
    [[nodiscard]] bool IsDroughtRevealed(const Drought& site, Simulation::Climate::Int player) const;
    [[nodiscard]] bool IsDroughtRelatedImprovement(Simulation::Climate::Int type, Simulation::Climate::Int improvement,
                                                   const GameCore::Map::Improvement::Builder& rules) const;

    [[nodiscard]] Simulation::Climate::Int GetNumDroughts(Simulation::Climate::Int type, Simulation::Climate::Int severity) const;
    [[nodiscard]] Simulation::Climate::Int GetNumDroughts() const;
    [[nodiscard]] Simulation::Climate::Int GetNumActiveDroughts(Simulation::Climate::Int type, Simulation::Climate::Int severity) const;
    Simulation::Climate::Int GetNumActiveDroughts() const;
    unsigned int GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    const Drought* GetActiveDroughtByIndex(Simulation::Climate::Int index) const;
    Simulation::Climate::Int GetDroughtPlots(const Drought& site, std::vector<Simulation::Climate::Int>& out) const;
    const Drought* GetActiveDroughtAtPlot(Simulation::Climate::Int plot) const;
    Simulation::Climate::Int GetActiveDroughtIDAtPlot(Simulation::Climate::Int plot) const;
};

class OneOffModel : protected virtual ClimateData {
protected:
    OneOffModel();

public:
    ~OneOffModel();
    const OneOff* GetOneOffByID(int id) const;
    int GetOneOffPlots(const OneOff& site, std::vector<int>& out) const;
};

struct ClimateDataModel : public virtual SeaLevelModel, public virtual AtmosphereModel,
                          public virtual ResourceModel, public virtual StormModel,
                          public virtual DroughtModel, public virtual OneOffModel {
    ClimateDataModel();
    ~ClimateDataModel();
    // Linux XP2 RVA 0x2730910
    [[nodiscard]] const ClimateData& GetValues() const { return *this; }
    // Linux XP2 RVA 0x243d5d0
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeLevel() const { return ClimateData::GetClimateChangeLevel(); }
    // Linux XP2 RVA 0x2975300
    [[nodiscard]] Simulation::Climate::Int GetClimateChangeFromRealism() const {
        return ClimateData::GetClimateChangeFromRealism();
    }
    Simulation::Climate::Int GetClimateChangeFromTemperature() const;

protected:
    explicit ClimateDataModel(FAutoArchive&);
};

struct ClimateDataHandler : ClimateDataModel {
    ClimateDataHandler(FAutoArchive&, Simulation::ResourceClimate&);
    ~ClimateDataHandler();
    [[nodiscard]] Storm* EditStormByID(GameCore::StormID);
    [[nodiscard]] Drought* EditDroughtByID(Simulation::Climate::Int);
    [[nodiscard]] OneOff* EditOneOffByID(Simulation::Climate::Int);
    // Linux XP2 RVA 0x2974320
    [[nodiscard]] GameCore::Game::Climate::ClimateData& EditValues() { return *this; }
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
};

struct Manager final : Simulation::Components::Component {
    FAutoArchiveClassContainer<Manager> m_syncArchive;
    ClimateDataHandler m_kValues;
    // The simulator can bind a terrain manager after coastal generation.
    // Keep its archive and handler together across terrain reinitialization.
    FAutoArchive terrain_archive;
    GameCore::Map::Terrain::CoastalLowlandDataHandler m_kCoastalLowlandData;
    GameCore::Map::Improvement::Yields* map;
    using Simulation::Components::Component::DoTurn;
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, Simulation::Components::Factory);
    static std::unique_ptr<Manager> CreateComponent(Simulation::Components::Game&, Simulation::ResourceClimate&);
    explicit Manager(Simulation::ResourceClimate& fuel, GameCore::Map::Improvement::Yields* rules = nullptr,
                     std::span<Simulation::Movement::Plot> plots = {});
    ~Manager() override;
    static void operator delete(Manager*, std::destroying_delete_t) noexcept;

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
    Simulation::Weather::Context*& weather = m_kValues.EditValues().weather;

    void Initialize(Simulation::Components::Game* parent, Simulation::Weather::Context* component);
    void Initialize(Simulation::Weather::Context* component) { Initialize(game, component); }
    void Initialize() override { Initialize(game, weather); }
    void Uninitialize() override;
    [[nodiscard]] GameCore::Game::Climate::ClimateData& EditValues();
    void InitializeLists(Simulation::Climate::Int turn);
    void PostUnserialize(Simulation::Climate::Int turn);
    void ClearFlood(Simulation::WorkerCityID city, Simulation::Climate::Int plot);
    void ClearCoastalFlooding(Simulation::WorkerCityID city);
    void ClearCoastalFlooding(const GameCore::City::Instance*);
    void Reset();
    [[nodiscard]] const StormModel& GetStormModel() const;
    [[nodiscard]] const DroughtModel& GetDroughtModel() const;
    // Linux XP2 RVA 0x2730900
    [[nodiscard]] const ClimateDataModel& GetClimateModel() const { return m_kValues; }
    // Linux XP2 RVA 0x2c87b90
    [[nodiscard]] const AtmosphereModel& GetAtmosphereModel() const { return m_kValues; }
    // Linux XP2 RVA 0x2a13520
    [[nodiscard]] const ResourceModel& GetResourceModel() const { return m_kValues; }
    // Linux XP2 RVA 0x2c87b40
    [[nodiscard]] const SeaLevelModel& GetSeaLevelModel() const { return m_kValues; }
    // Linux XP2 RVA 0x2730cc0
    [[nodiscard]] const GameCore::Game::Climate::ClimateData& GetValues() const { return GetClimateModel().GetValues(); }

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
        m_kValues.SetClimateChangeForLastSeaLevelEvent(value);
    }
    // Linux XP2 RVA 0x2974590
    void SetSeverityForLastSeaLevelEvent(Simulation::Climate::Int value) {
        m_kValues.SetSeverityForLastSeaLevelEvent(value);
    }
    // Linux XP2 RVA 0x2df1f60
    void ChangeTilesFlooded(Simulation::Climate::Int delta) { m_kValues.ChangeTilesFlooded(delta); }
    // Linux XP2 RVA 0x2df1f80
    void ChangeTilesSubmerged(Simulation::Climate::Int delta) { m_kValues.ChangeTilesSubmerged(delta); }

    void SequesterCarbon(Simulation::Climate::Int player, Simulation::Climate::Int amount, bool major);
    [[nodiscard]] Simulation::Climate::Int GetFloodBarrierCostMultiplier(const GameCore::Map::Improvement::Yields&, Simulation::WorkerCityID,
        Simulation::Climate::Int per_tile, Simulation::Climate::Int per_sea_level) const;
    [[nodiscard]] Simulation::Climate::Int GetCurrentTurnDeforestationPoints();
    void DoTurn(Simulation::Climate::Int turn, std::span<const Simulation::Climate::Int> alive_majors, Simulation::Climate::Int setting);

    void AddIce(Simulation::Climate::Int plot, Simulation::Climate::Int event);
    [[nodiscard]] Simulation::Climate::Int GetIceLossEvent(Simulation::Climate::Int plot) const;
    void MeltIce(Simulation::Climate::Int event);
    [[nodiscard]] int GetCoastalLowlandType(int plot) const {
        return int(m_kCoastalLowlandData.GetCoastalLowlandType(plot));
    }
    void InitializeCoastalLowlands(std::span<const Simulation::BuildingDefinition> buildings) {
        m_kCoastalLowlandData.Initialize(buildings);
    }
    const auto& GetList() const { return m_kCoastalLowlandData.GetList(); }
    auto& EditList() { return m_kCoastalLowlandData.EditList(); }
    const auto* GetCoastalLowLand(int plot) const { return m_kCoastalLowlandData.GetCoastalLowLand(plot); }
    auto* EditCoastalLowLand(int plot) { return m_kCoastalLowlandData.EditCoastalLowLand(plot); }
    bool IsFlooded(int plot) const { return m_kCoastalLowlandData.IsFlooded(plot); }
    bool IsSubmerged(int plot) const { return m_kCoastalLowlandData.IsSubmerged(plot); }
    bool IsProtected(int plot) const { return m_kCoastalLowlandData.IsProtected(plot); }
    void OnPlotCityOwnershipChanged(Simulation::PlotCoord location, Simulation::WorkerCityID current, Simulation::WorkerCityID previous);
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
