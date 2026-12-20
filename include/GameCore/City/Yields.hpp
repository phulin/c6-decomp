#pragma once

#include "GameCore/City/YieldPerTerrainType.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "Simulation/BuildingYields.hpp"
#include "Simulation/CityYieldEffects.hpp"
#include "Simulation/Economic.hpp"
#include "Simulation/WorshipYields.hpp"
#include "TrackedAttributes.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <vector>

namespace GameCore::Player { struct Diplomacy; struct Improvements; }
namespace GameCore::City {
struct BuildQueue;
struct Citizens;
struct Gold;
struct Religion;
struct Resources;
struct Trade;
}
namespace GameCore::Trade { struct Manager; }
namespace Simulation { struct City; }
namespace Simulation::Tourism { struct City; }
namespace Simulation::PlotYield { struct CityState; struct DistrictState; }

namespace Simulation {

// Borrow the live components for the duration of the query. Plot and district
// indices are resolved in city order. Definition rows use collection indices.
struct CityYields {
    using Index = std::int32_t;
    using Hash = std::uint32_t;
    const City& city;
    const GameCore::City::Citizens& citizens;
    const GameCore::City::BuildQueue& queue;
    const GameCore::Map::Improvement::Yields& rules;
    const PlotYield::CityState& state;
    std::vector<CityYieldEffects> effects = std::vector<CityYieldEffects>(
        CityYieldCount(rules));
    Index game_era = 0;
    bool fully_powered = false, capital = false;
    Happiness happiness = Happiness::Content;
    // NPC cities can evaluate production before their first turn refresh.
    const Economic* economic = nullptr;
    Index loyalty_q8 = 100 * 256;
    std::vector<HappinessYield> happiness_modifiers{};
    std::vector<Index> outside_improvements{}, improvement_plots{};
    std::vector<GameCore::City::YieldPerTerrainType> terrain_yields{};
    // Map index to working city ID, independently of the owning city.
    std::map<Index, Hash> working_cities{};
    std::vector<BuildingYields> buildings{};
    std::vector<BuildingAdjustment> adjustments{}, modifiers{}, city_states{};
    std::vector<FeatureAdjustment> features{};
    std::vector<PlotYield::Change> wonder_changes{};
    std::map<Index, Index> build_building{}; // Player replacements.
    std::map<Index, RegionalDistrict> regional_districts{}; // By map index.
    // For regional effects, rules.cities holds the owner's other cities.
    std::map<Hash, bool> other_power{}; // By city ID.
    Index district_count = 0; // GetNumDistricts(true, true, false, true, true)
    std::function<Index(const PlotYield::DistrictState&, Index)> district_yield{};
    std::vector<Index> local_resources{}; // CountLocalResourceTypes(type, true).
    Index gold_per_citizen = 0;
    const GameCore::City::Trade* trade = nullptr;
    const GameCore::City::Gold* gold = nullptr;
    // Empty queries mean the city has no applicable routes.
    GameCore::Trade::Manager* trade_manager = nullptr;
    const GameCore::City::Religion* religion = nullptr;
    // Resolve majority religion, valid founder and worship building.
    std::function<std::optional<WorshipYields>(Index)> worship{};
    std::optional<Index> established_governor_titles{};
    Hash project = 0xffffffffu;
    bool locked = false;
    mutable std::vector<std::optional<Index>> cache = std::vector<std::optional<Index>>(effects.size());

    const Tourism::City* great_work_source = nullptr;
    const GameCore::City::Resources* resources = nullptr;
    const GameCore::Player::Improvements* improvements = nullptr; // Borrow the live list for outside-territory yields.

    [[nodiscard]] Index GetPlotWorkers(const GameCore::Map::IInstance::Plot& plot) const;
    [[nodiscard]] Index GetYieldFromTiles(Index yield) const;
    [[nodiscard]] Index GetYieldFromPopulation(Index yield) const;
    [[nodiscard]] Index GetGoldFromCitizens() const;
    [[nodiscard]] Index GetGenericEquivalent(Index type) const;
    [[nodiscard]] BuildingAdjustment* FindUpdateModifier(Index type, Index yield);
    void ChangeYieldModifier(Index type, Index yield, Index delta);
    void RemoveYieldModifier(Index type, Index yield);
    [[nodiscard]] BuildingAdjustment* FindUpdateChange(Index type, Index yield);
    void ChangeYieldChange(Index type, Index yield, Index delta);
    void RemoveYieldChange(Index type, Index yield);
    [[nodiscard]] BuildingAdjustment* FindUpdateChangeCityStates(Index type, Index yield);
    void ChangeYieldChangeCityStates(Index type, Index yield, Index delta);
    void RemoveYieldChangeCityStates(Index type, Index yield);
    void ChangeYieldChangeFromFeature(Index feature, Index yield, Index delta);
    void ChangeWonderYieldChange(Index yield, Index delta);
    [[nodiscard]] const BuildingAdjustment* FindYieldModifier(Index type, Index yield) const;
    [[nodiscard]] const BuildingAdjustment* FindYieldChange(Index type, Index yield) const;
    [[nodiscard]] const BuildingAdjustment* FindYieldChangeCityStates(Index type, Index yield) const;
    [[nodiscard]] Index GetYieldChange(Index type, Index yield) const;
    [[nodiscard]] Index GetYieldChangeFromFeature(Index feature, Index yield) const;
    [[nodiscard]] Index GetYieldModifier(Index type, Index yield) const;
    [[nodiscard]] Index GetYieldChangeCityStates(Index type, Index yield) const;
    [[nodiscard]] Index CalculateYieldFromBuildingType(Index type, Index yield, bool powered) const;
    [[nodiscard]] Index ApplyYieldModifiers(Index base_q8, Index type, Index yield) const;
    [[nodiscard]] Index CalculateYieldFromOwnedBuilding(Index type, Index yield) const;
    [[nodiscard]] Index CalculateRegionalYield(Index type, Index yield, Index& sum_q8) const;
    [[nodiscard]] bool IsAllowIncomingRegionalStacking(Index yield) const;
    [[nodiscard]] TrackedValue CalculateYieldFromBuildings(Index yield) const;
    [[nodiscard]] Index GetYieldFromBuildings(Index yield) const;
    [[nodiscard]] TrackedValue CalculateYieldFromDistricts(Index yield) const;
    [[nodiscard]] Index GetYieldFromOutgoingTradeRoutes(Index yield) const;
    [[nodiscard]] Index GetYieldFromIncomingTradeRoutes(Index yield) const;
    [[nodiscard]] Index GetYieldFromMajorTradePartners(Index yield) const;
    [[nodiscard]] Index GetYieldFromForeignRoutesPassingThrough(Index yield) const;
    [[nodiscard]] Index GetCalculatedResourceYieldByCount(Index yield) const;
    [[nodiscard]] Index GetCalculatedYieldByNumberOfResources(Index yield) const;
    [[nodiscard]] Index CalculateYieldPerTerrainType(Index yield) const;
    [[nodiscard]] Index GetYieldOffsetFromFaith(Index yield) const;
    void AddProductionSpecificYield(GameAttribute& value, Index yield, Hash kind) const;
    [[nodiscard]] GameAttribute CalculateProductionSpecificYield(Index yield, Hash kind) const;
    void AddCityHappinessModifier(Happiness, Index yield, Index person_class, Index percent, Index points);
    void RemoveCityHappinessModifier(Happiness, Index yield, Index person_class, Index percent, Index points);
    [[nodiscard]] Index GetCityHappinessYieldModifier(Happiness level, Index yield) const;
    [[nodiscard]] Index GetHappinessNonFoodYieldModifier(Happiness level, Index yield) const;
    [[nodiscard]] Index GetPowerYieldModifier(Index yield) const;
    [[nodiscard]] GameAttribute CalculateYield(Index yield, Hash kind) const;
    [[nodiscard]] GameAttribute CalculateYield(Index yield) const;
    [[nodiscard]] Index GetYield(Index yield, Hash kind) const;
    [[nodiscard]] Index GetYield(Index yield) const;
    [[nodiscard]] Index GetProductionYield() const;
    [[nodiscard]] Index GetProductionYield(Hash kind) const;
    const GameCore::Player::Diplomacy* diplomacy = nullptr;
    void OnGameStateLocked(bool value);
    void ClearProjectYields();
};

} // namespace Simulation
