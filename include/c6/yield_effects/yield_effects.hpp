#pragma once

#include "c6/found_city/found_city.hpp"

namespace c6::yield_effects {

using found_city::Record;
using Id = std::int32_t;

// Argument processor results. Numeric values are still signed Q8.
struct Arguments {
    Id yield = -1, amount_q8 = 0;
    Id building = -1, district = -1, terrain = -1, feature = -1;
    bool city_states_only = false;
    Id yield_to_mirror = -1, yield_to_grant = -1;
    Id required_appeal_q8 = 0, tiles_required_q8 = 256, yield_change_q8 = 0;
};

struct AdjustBuildingYieldModifier {
    Id building = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityYieldChange {
    std::vector<Id> yields{}, amounts{};
    bool Initialize(std::span<const Id> types, std::span<const Id> amounts_q8);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityYieldModifierFromFaith {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityYieldPerDistrict {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityYieldPerTerrainType {
    Id terrain = -1, yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustDistrictBaseYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

};

struct AdjustDistrictExtraRegionalYield {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictWork&) const;
    bool Remove(DistrictWork&) const;

};

struct AdjustDistrictYieldBasedOnAdjacencyBonus {
    Id source = -1, target = -1;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

};

struct AdjustDistrictYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

};

struct AdjustDistrictYieldModifier {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictYields&) const;
    bool Remove(DistrictYields&) const;

};

struct AdjustFollowerYieldModifier {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustPlayerYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(initialization::Player&, const plot_yield::YieldTypes&) const;
    bool Remove(initialization::Player&, const plot_yield::YieldTypes&) const;

};

struct AdjustResourceYieldByCount {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustWonderYieldChange {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustYieldByNumberOfResources {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct CityAdjustBuildingFeatureYieldChange {
    Id feature = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustBuildingYieldChange {
    Id building = -1, yield = -1, amount = 0;
    bool city_states_only = false;
    bool Initialize(const Arguments&);
    bool Apply(Record&);
    bool Remove(Record&);

};

struct AdjustBuildingYieldModifiersForDistrict {
    Id district = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(Record&, std::span<const Id> indices = {}) const;
    bool Remove(Record&, std::span<const Id> indices = {}) const;

};

struct AdjustCityAllYieldsChange {
    Id amount = 0;
    bool Initialize(const Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(Record&, std::span<const Id> indices = {}) const;
    bool Remove(Record&, std::span<const Id> indices = {}) const;

};

struct AdjustCityAllowedIncomingRegionalStacking {
    Id yield = -1;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityYieldPerPopulation {
    Id yield = -1;
    float amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustDistrictYieldBasedOnAppeal {
    Id district = -1, yield = -1, minimum = 0, tiles = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(plot_yield::CityState&) const;
    bool Remove(plot_yield::CityState&) const;

};

struct AdjustCityYieldFromPoweredBuilding {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

struct AdjustCityYieldPerTerrainClassCities {
    Id yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

};

} // namespace c6::yield_effects
