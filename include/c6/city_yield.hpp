#pragma once

#include "c6/attribute.hpp"
#include "c6/plot_yield.hpp"
#include "c6/religion.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <vector>

namespace c6 {

namespace diplomacy { struct PlayerDiplomacy; }
namespace tourism { struct City; }
namespace builder { struct Player; }
struct CityGold;
namespace found_city { struct CityResources; }

struct CityYieldEffects {
    std::int32_t extra_per_population_q8 = 0, per_district = 0;
    std::int32_t per_major_partner_q8 = 0, per_foreign_route_q8 = 0;
    std::int32_t great_works = 0, per_resource_count = 0, per_resource_type = 0;
    std::int32_t change = 0, project_q8 = 0, from_faith_percent = 0;
    std::int32_t follower_percent = 0, per_title_percent_q8 = 0;
    std::int32_t modifier_percent = 0, diplomatic_percent = 0;
    std::int32_t powered_row_bonus = 0, regional_stacking = 0;
};

struct ProductionYield {
    std::int32_t bonus = 0;
};

struct DistrictCopy {
    std::int32_t old_yield, new_yield;
};

struct DistrictAppeal {
    std::int32_t yield, minimum, amount;
};

struct YieldIndexList {
    std::vector<std::int32_t> values;
    std::int32_t fallback = 0;
    [[nodiscard]] std::int32_t& operator[](std::int32_t index);
    [[nodiscard]] const std::int32_t& operator[](std::int32_t index) const;

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>
public:
    // XP2 declaration 0x2129a60
    ~IndexList();
    // XP2 declaration 0x212cfc0
    IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&);
    // XP2 declaration 0x2134160
    IndexList(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &);
    // XP2 declaration 0x2195310
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&);
    // XP2 declaration 0x28b2d70
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &);
    // XP2 declaration 0x2129a30
    IndexList();
    // XP2 declaration 0x2920e40
    IndexList(const int & init);
    // XP2 declaration 0x2dd8c80
    void Initialize(const int & init);
    // XP2 declaration 0x2194fa0
    void Reset();
    // XP2 declaration 0x2194a20
    void Reset(const int & value);
    // XP2 declaration 0x2194ee0
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2195040
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x289a1a0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // XP2 declaration 0x289a1b0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2195000
    std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
#endif // XP2 scaffold
};

struct AdjacencyBonusMirror {
    std::int32_t old_yield, new_yield, count = 1;
    [[nodiscard]] bool MatchesAddition(std::int32_t from, std::int32_t to) const;
    [[nodiscard]] bool MatchesRemoval(std::int32_t from, std::int32_t to) const;
};

// Whole units. Changes and modifiers are indexed by the initialized yield collection.
struct DistrictYields {
    using Index = std::int32_t;
    const plot_yield::Rules& rules;
    const plot_yield::DistrictState& state;
    const Map::Plot& plot;
    YieldIndexList changes{std::vector<Index>(rules.defs.yields.empty() ? 6 : rules.defs.yields.size())};
    YieldIndexList base_changes{std::vector<Index>(changes.values.size())};
    YieldIndexList adjacency_percent{std::vector<Index>(changes.values.size())};
    std::vector<DistrictAppeal> appeal{};
    std::vector<AdjacencyBonusMirror> mirrors{};

    void AddAppealYieldChange(Index yield, Index minimum, Index amount);
    void RemoveAppealYieldChange(Index yield, Index minimum, Index amount);
    void ChangeYieldChange(Index yield, Index amount);
    void ChangeBaseYieldChange(Index yield, Index amount);
    void ChangeAdjacencyYieldModifier(Index yield, Index percent);
    void AddYieldAdjacencyBonusMirror(Index from, Index to);
    void RemoveYieldAdjacencyBonusMirror(Index from, Index to);
    [[nodiscard]] Index GetYieldChange(Index yield) const;
    [[nodiscard]] Index GetBaseYieldChange(Index yield) const;
    [[nodiscard]] Index GetAdjacencyYieldModifier(Index yield) const;

    [[nodiscard]] Index GetAppealYield(Index yield) const;
    [[nodiscard]] Index GetAdjacencyYield(Index yield, bool modified) const;
    [[nodiscard]] Index GetBaseYield(Index yield) const;
    [[nodiscard]] Index GetYield(Index yield) const;
};

struct BuildingYields {
    std::vector<plot_yield::Change> changes{}, powered{}, per_era{};
    bool valid = true, wonder = false;
    std::vector<std::int32_t> replaces{};
    std::vector<std::optional<DistrictCopy>> copies{};
    // Resolved GetDistrict(GetBuildDistrict(prerequisite), false).
    const plot_yield::DistrictState* prerequisite = nullptr;
    std::int32_t regional_range = 0, cost = 0;
    std::vector<std::int32_t> mutually_exclusive{};
};

struct BuildingAdjustment {
    std::int32_t building, yield, amount;
};

struct FeatureAdjustment {
    std::int32_t feature, yield, amount;
};

struct TerrainYield {
    [[nodiscard]] bool Matches(const TerrainYield& row) const;
    std::int32_t terrain, yield, amount_q8;
};

struct RegionalDistrict {
    std::int32_t range = 0;
    std::vector<plot_yield::Change> extra{};
};

struct HappinessYield {
    Happiness happiness;
    std::int32_t yield, percent;
    std::int32_t person_class = -1, points = 0;
};

struct WorshipYields {
    std::int32_t founder, building;
    std::span<const WorshipModifier> modifiers{};

    [[nodiscard]] std::int32_t GetReligiousBuildingYieldMultiplier(
        std::int32_t yield, bool domestic) const;
};

// Borrow the live components for the duration of the query. Plot and district
// indices are resolved in city order. Definition rows use collection indices.
struct CityYields {
    using Index = std::int32_t;
    using Hash = std::uint32_t;
    const City& city;
    const CityCitizens& citizens;
    const CityBuildQueue& queue;
    const plot_yield::Rules& rules;
    const plot_yield::CityState& state;
    std::vector<CityYieldEffects> effects = std::vector<CityYieldEffects>(
        rules.defs.yields.empty() ? 6 : rules.defs.yields.size());
    ProductionYield unit{}, building{}, district{};
    Index game_era = 0;
    bool fully_powered = false, capital = false;
    Happiness happiness = Happiness::Content;
    Index loyalty_q8 = 100 * 256;
    std::vector<HappinessYield> happiness_modifiers{};
    std::vector<Index> outside_improvements{}, improvement_plots{};
    std::vector<TerrainYield> terrain_yields{};
    // Map index to working city ID, independently of the owning city.
    std::map<Index, Hash> working_cities{};
    std::vector<BuildingYields> buildings{};
    std::vector<BuildingAdjustment> adjustments{}, modifiers{}, city_states{};
    std::vector<FeatureAdjustment> features{};
    std::vector<plot_yield::Change> wonder_changes{};
    std::map<Index, Index> build_building{}; // Player replacements.
    std::map<Index, RegionalDistrict> regional_districts{}; // By map index.
    // For regional effects, rules.cities holds the owner's other cities.
    std::map<Hash, bool> other_power{}; // By city ID.
    Index district_count = 0; // GetNumDistricts(true, true, false, true, true)
    std::function<Index(const plot_yield::DistrictState&, Index)> district_yield{};
    std::vector<Index> local_resources{}; // CountLocalResourceTypes(type, true).
    Index major_partners = 0, foreign_routes = 0, gold_per_citizen = 0;
    const CityGold* gold = nullptr;
    // Empty queries mean the city has no applicable routes.
    std::function<Index(WorkerCityID, Index yield)> outgoing_q8{}, incoming_q8{};
    const religion::CityReligion* religion = nullptr;
    // Resolve majority religion, valid founder and worship building.
    std::function<std::optional<WorshipYields>(Index)> worship{};
    std::optional<Index> established_governor_titles{};
    Hash project = 0xffffffffu;
    bool locked = false;
    mutable std::vector<std::optional<Index>> cache = std::vector<std::optional<Index>>(effects.size());

    const tourism::City* great_work_source = nullptr;
    const found_city::CityResources* resources = nullptr;
    const builder::Player* improvements = nullptr; // Borrow the live list for outside-territory yields.

    [[nodiscard]] Index GetPlotWorkers(const Map::Plot& plot) const;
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
    void AddYieldPerTerrainType(Index terrain, Index yield, Index amount_q8);
    void RemoveYieldPerTerrainType(Index terrain, Index yield, Index amount_q8);
    [[nodiscard]] Index CalculateYieldPerTerrainType(Index yield) const;
    [[nodiscard]] Index GetYieldOffsetFromFaith(Index yield) const;
    void ChangeBuildingProductionBonus(Index delta);
    [[nodiscard]] Index GetBuildingProductionBonus() const;
    void ChangeDistrictProductionBonus(Index delta);
    [[nodiscard]] Index GetDistrictProductionBonus() const;
    void ChangeUnitProductionBonus(Index delta);
    [[nodiscard]] Index GetUnitProductionBonus() const;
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
    const diplomacy::PlayerDiplomacy* diplomacy = nullptr;
    void OnGameStateLocked(bool value);
    void ClearProjectYields();
};

} // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Economic::Shared::Instance
namespace GameCore::Rules::Economic::Shared {
class Instance {
public:
    // XP2 declaration 0x26ad940
    static uint GetUnitCostGroup(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x26ad9e0
    static uint GetBuildingCostGroup(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x26ada80
    static uint GetDistrictCostGroup(GameCore::DistrictTypes eDistrict);
};
}
#endif // XP2 scaffold
