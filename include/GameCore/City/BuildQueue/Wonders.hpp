#pragma once

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Influence.hpp"

namespace Simulation {
struct ImprovementCapture;
struct BuildingWork;
struct ProductionDiagnostics;
struct DistrictWork;
}

namespace GameCore::Game::Climate { struct Manager; }
namespace GameCore::Player { struct Stats; }
namespace Simulation::Harvest { struct World; }
namespace GameCore::Game::Fallout { struct Manager; }

namespace Simulation::Wonders {

using Builder::Id;
using Builder::Hash;
using Plot = GameCore::Map::IInstance::Plot;
using CityRecord = GameCore::City::Instance;

struct Definition {
    bool river = false, coast = false, lake = false, adjacent_land = false, not_lake = false;
    bool adjacent_mountain = false, adjacent_capital = false;
    Id adjacent_improvement = -1, adjacent_district = -1, adjacent_resource = -1;
    std::set<Id> required_features{}, valid_features{}, valid_terrains{};
    bool bridge = false, canal = false;
};

struct Permissions {
    bool potential = false, remove_feature = false, harvest = false;
    bool skip_district = false, valid_feature = false;
};

enum class WonderNotice { own, met, unmet, salvage };

struct World {
    GameCore::Map::Improvement::Builder& builder;
    std::map<Id, Definition> definitions{}; // Building collection indices
    std::set<Id> removable_improvements{}, valid_wonder_placement{}, shallow_terrains{};
    Id lake_max_size = 9;
    GameCore::Game::Fallout::Manager* fallout = nullptr;
    GameCore::Game::Climate::Manager* climate = nullptr;
    std::map<Id, const ImprovementCapture*> improvements{};
    std::function<bool(const Plot&)> can_have_canal{};
    std::function<Id(const Plot&)> canal_wonder_direction{};
    std::map<Id, Id> feature_remove_tech{}, first_harvest_tech{};
    std::map<Id, std::vector<std::pair<Id, bool>>> chop_rules{}; // Player to ordered (feature, banned)
    std::map<Id, Id> prevent_harvest{}; // Player to modifier count
    Harvest::World* harvest = nullptr; // Shared harvest rows, modifiers, previews and terrain updates.
    UnitPillage::World* pillage = nullptr;
    bool shutting_down = false;
    std::function<void(CityRecord&, DistrictWork&)> report_destroy{}, player_destroy{}, game_destroy{};
    std::function<void(CityRecord&, Id plot)> destroy_district{}; // Release externally allocated district.
    void DestroyDistrict(CityRecord&, DistrictWork*);

    std::map<Id, GameCore::Player::Stats*> statistics{};
    std::function<bool(Id recipient, Id owner)> has_met{};
    std::function<void(WonderNotice, Id recipient, WorkerCityID city, Id building, Id plot, Id amount)> notify{};
    std::function<bool(const Plot&, const Plot& connection, bool)> can_connect_canal{};
    void MarkAdjacentCitiesNavigable(const Plot& site);
    void RemoveWonderFromCities(Id building, WorkerCityID winner);
    void VisitCanalConnections(GameCore::City::BuildQueue&, const Plot& site,
        const std::function<void(GameCore::City::Districts&, Id, const Plot&)>& visit) const;

    [[nodiscard]] bool IsChopBanned(Id player, Id feature) const;
    [[nodiscard]] bool IsPreventHarvestResource(Id player) const;
    [[nodiscard]] bool LandmassIsLake(bool water, Id size) const;
    [[nodiscard]] bool CanPlayerRemoveFeature(const Plot*, Id player, bool visible_only = false,
                                              ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanPlayerHarvestResource(const Plot*, Id player, bool ignore_tech,
                                               bool allow_improvement, ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool IsLake(const Plot&) const;
    [[nodiscard]] bool CanCityRemoveFeature(const Plot*, const CityRecord&, bool potential) const;
    [[nodiscard]] bool CanCityAutoHarvestResource(const Plot*, const CityRecord&, bool potential) const;
    [[nodiscard]] bool CanHaveWonder(const Plot*, Id building, Id player, Permissions,
                                     const CityRecord* city) const;
    [[nodiscard]] bool CanHaveWonder(const Plot*, Id building, Id player, Hash city) const;
    bool SetWonderType(const Plot*, Id building, Id player);
    bool SetWonderType(Id x, Id y, Id building, Id player);
};

void SetWonderType(PlotYield::Plot& plot, Id building);

struct AdjacentImprovement {
    const World& world;
    Id required;
    bool found = false;
    void operator()(const Plot* plot);
};

struct AdjacentFeature {
    const GameCore::Map::Improvement::Yields& world;
    std::vector<Id> multipliers_q8;
    Id result_q8 = 256;
    void operator()(const Plot* plot);
};

struct Construction {
    World& world;
    CityRecord& city;
    [[nodiscard]] const Plot* GetBestWonderLocation(Id building) const;
    std::function<void(Id building, Id plot)> pre_create{};
    std::function<void()> reallocate_citizens{};
    Id free_tiles = 2;
    std::function<void(Id count, bool)> acquire_plots{};
    std::vector<Id> yield_percent{};
    [[nodiscard]] Id GetYieldPerWonderComplete(Id yield) const;
    void ChangeYieldPerWonderComplete(Id yield, Id delta);

    GameCore::Player::Influence* influence = nullptr;
    Influence::Observer observe_influence{};
    bool OnPreCreateWonder(Id building, const Plot& site);
    void WonderConstructionComplete(Id building, Id plot, bool transfer);
    void PostWonderConstructionComplete(Id building, bool transfer);

    // Placement portions of CanConstruct and PreCreateBuilding.
    [[nodiscard]] bool Allows(Id building, Id plot, ProductionDiagnostics* = nullptr) const;
    bool Start(Id building, Id plot, const BuildingWork& work);
};

} // namespace Simulation::Wonders
