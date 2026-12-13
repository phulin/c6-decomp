#include "c6/yield_effects.hpp"

#include <cmath>
#include <stdexcept>

namespace c6::yield_effects {
namespace {

Id negate(Id value) {
    return static_cast<Id>(0u - static_cast<std::uint32_t>(value));
}

Id build_building(const Record& city, Id type) {
    if (const auto* production = city.queue.effects.buildings) {
        if (production->player) return production->player->GetBuildBuilding(type);
        if (production->build_building) return production->build_building(type);
    }
    const auto& replacements = city.yields.value().build_building;
    const auto it = replacements.find(type);
    return it == replacements.end() ? type : it->second;
}

void change_district_buildings(Record& city, Id district, Id yield, Id delta, std::span<const Id> indices) {
    const auto* production = city.queue.effects.buildings;
    if (!production) throw std::logic_error("missing building definitions for district yields");
    const auto definitions = production->definitions;
    if (!indices.empty() && indices.size() != definitions.size())
        throw std::invalid_argument("expected one collection index per building definition");
    for (Id i = 0; i < std::ssize(definitions); ++i) {
        const auto prerequisite = definitions[i].rules.prerequisite_district;
        if (prerequisite == -1 || prerequisite != district) continue;
        const auto type = indices.empty() ? i : indices[i];
        if (type != -1) city.yields.value().ChangeYieldModifier(type, yield, delta);
    }
}

// The float holds a rounded Q8 value. Use a wider intermediate for +2^31.
Id population_q8(float amount) {
    return static_cast<Id>(static_cast<std::int64_t>(std::floor(amount * 256.0f)));
}

} // namespace

// Linux XP2 RVA 0x23456b0
bool AdjustBuildingYieldModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    building = args.building;
    yield = args.yield;
    return building != -1 && yield != -1;
}

// Linux XP2 RVA 0x23457b0
bool AdjustBuildingYieldModifier::Apply(Record& city) const {
    city.yields.value().ChangeYieldModifier(building, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23457e0
bool AdjustBuildingYieldModifier::Remove(Record& city) const {
    city.yields.value().ChangeYieldModifier(building, yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x2348dd0
bool AdjustCityYieldChange::Initialize(std::span<const Id> types, std::span<const Id> amounts_q8) {
    yields.assign(types.begin(), types.end());
    amounts.clear();
    for (const auto value : amounts_q8) amounts.push_back(value >> 8);
    return true;
}

// Linux XP2 RVA 0x2348f30
bool AdjustCityYieldChange::Apply(Record& city) const {
    for (std::size_t i = 0; i < yields.size(); ++i)
        if (i < amounts.size()) city.ChangeYieldChange(yields[i], amounts[i]);
    return true;
}

// Linux XP2 RVA 0x2348fc0
bool AdjustCityYieldChange::Remove(Record& city) const {
    for (std::size_t i = 0; i < yields.size(); ++i)
        if (i < amounts.size()) city.ChangeYieldChange(yields[i], negate(amounts[i]));
    return true;
}

// Linux XP2 RVA 0x2349490
bool AdjustCityYieldModifierFromFaith::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2349550
bool AdjustCityYieldModifierFromFaith::Apply(Record& city) const {
    city.ChangeYieldModifierFromFaithCity(yield, amount);
    return true;
}

// Linux XP2 RVA 0x2349570
bool AdjustCityYieldModifierFromFaith::Remove(Record& city) const {
    city.ChangeYieldModifierFromFaithCity(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23495b0
bool AdjustCityYieldPerDistrict::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2349670
bool AdjustCityYieldPerDistrict::Apply(Record& city) const {
    city.ChangeYieldPerDistrict(yield, amount);
    return true;
}

// Linux XP2 RVA 0x2349690
bool AdjustCityYieldPerDistrict::Remove(Record& city) const {
    city.ChangeYieldPerDistrict(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x2349860
bool AdjustCityYieldPerTerrainType::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    terrain = args.terrain;
    return true;
}

// Linux XP2 RVA 0x2349950
bool AdjustCityYieldPerTerrainType::Apply(Record& city) const {
    city.yields.value().AddYieldPerTerrainType(terrain, yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2349990
bool AdjustCityYieldPerTerrainType::Remove(Record& city) const {
    city.yields.value().RemoveYieldPerTerrainType(terrain, yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x234a2c0
bool AdjustDistrictBaseYieldChange::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234a380
bool AdjustDistrictBaseYieldChange::Apply(DistrictYields& district) const {
    district.ChangeBaseYieldChange(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234a3a0
bool AdjustDistrictBaseYieldChange::Remove(DistrictYields& district) const {
    district.ChangeBaseYieldChange(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x234a680
bool AdjustDistrictExtraRegionalYield::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234a740
bool AdjustDistrictExtraRegionalYield::Apply(DistrictWork& district) const {
    district.ChangeExtraRegionalYield(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234a760
bool AdjustDistrictExtraRegionalYield::Remove(DistrictWork& district) const {
    district.ChangeExtraRegionalYield(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x234aed0
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Initialize(const Arguments& args) {
    source = args.yield_to_mirror;
    target = args.yield_to_grant;
    return true;
}

// Linux XP2 RVA 0x234af80
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Apply(DistrictYields& district) const {
    district.AddYieldAdjacencyBonusMirror(source, target);
    return true;
}

// Linux XP2 RVA 0x234afa0
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Remove(DistrictYields& district) const {
    district.RemoveYieldAdjacencyBonusMirror(source, target);
    return true;
}

// Linux XP2 RVA 0x234afe0
bool AdjustDistrictYieldChange::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234b0a0
bool AdjustDistrictYieldChange::Apply(DistrictYields& district) const {
    district.ChangeYieldChange(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234b0c0
bool AdjustDistrictYieldChange::Remove(DistrictYields& district) const {
    district.ChangeYieldChange(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x234b100
bool AdjustDistrictYieldModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234b1c0
bool AdjustDistrictYieldModifier::Apply(DistrictYields& district) const {
    district.ChangeAdjacencyYieldModifier(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234b1e0
bool AdjustDistrictYieldModifier::Remove(DistrictYields& district) const {
    district.ChangeAdjacencyYieldModifier(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c400
bool AdjustFollowerYieldModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234c4c0
bool AdjustFollowerYieldModifier::Apply(Record& city) const {
    city.ChangeFollowerYieldModifier(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234c4e0
bool AdjustFollowerYieldModifier::Remove(Record& city) const {
    city.ChangeFollowerYieldModifier(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x2352540
bool AdjustPlayerYieldChange::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2352600
bool AdjustPlayerYieldChange::Apply(initialization::Player& player, const plot_yield::YieldTypes& types) const {
    player.ChangeYieldRate(yield, amount, types);
    return true;
}

// Linux XP2 RVA 0x2352620
bool AdjustPlayerYieldChange::Remove(initialization::Player& player, const plot_yield::YieldTypes& types) const {
    player.ChangeYieldRate(yield, negate(amount), types);
    return true;
}

// Linux XP2 RVA 0x2353dc0
bool AdjustResourceYieldByCount::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2353e80
bool AdjustResourceYieldByCount::Apply(Record& city) const {
    city.resources.ChangeResourceYieldByCount(yield, amount);
    return true;
}

// Linux XP2 RVA 0x2353ea0
bool AdjustResourceYieldByCount::Remove(Record& city) const {
    city.resources.ChangeResourceYieldByCount(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x235ccb0
bool AdjustWonderYieldChange::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x235cd70
bool AdjustWonderYieldChange::Apply(Record& city) const {
    city.yields.value().ChangeWonderYieldChange(yield, amount);
    return true;
}

// Linux XP2 RVA 0x235cd90
bool AdjustWonderYieldChange::Remove(Record& city) const {
    city.yields.value().ChangeWonderYieldChange(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x235cdd0
bool AdjustYieldByNumberOfResources::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x235ce90
bool AdjustYieldByNumberOfResources::Apply(Record& city) const {
    city.resources.ChangeYieldByNumberOfResources(yield, amount);
    return true;
}

// Linux XP2 RVA 0x235ceb0
bool AdjustYieldByNumberOfResources::Remove(Record& city) const {
    city.resources.ChangeYieldByNumberOfResources(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x235e9f0
bool CityAdjustBuildingFeatureYieldChange::Initialize(const Arguments& args) {
    feature = args.feature;
    yield = args.yield;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235eae0
bool CityAdjustBuildingFeatureYieldChange::Apply(Record& city) const {
    city.yields.value().ChangeYieldChangeFromFeature(feature, yield, amount);
    return true;
}

// Linux XP2 RVA 0x235eb10
bool CityAdjustBuildingFeatureYieldChange::Remove(Record& city) const {
    city.yields.value().ChangeYieldChangeFromFeature(feature, yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a2030
bool AdjustBuildingYieldChange::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    building = args.building;
    yield = args.yield;
    city_states_only = args.city_states_only;
    return true;
}

// Linux XP2 RVA 0x23a2150
bool AdjustBuildingYieldChange::Apply(Record& city) {
    building = build_building(city, building);
    if (building != -1) {
        auto& rates = city.yields.value();
        if (city_states_only) rates.ChangeYieldChangeCityStates(building, yield, amount);
        else rates.ChangeYieldChange(building, yield, amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a21c0
bool AdjustBuildingYieldChange::Remove(Record& city) {
    building = build_building(city, building);
    if (building != -1) {
        auto& rates = city.yields.value();
        if (city_states_only) rates.ChangeYieldChangeCityStates(building, yield, negate(amount));
        else rates.ChangeYieldChange(building, yield, negate(amount));
    }
    return true;
}

// Linux XP2 RVA 0x23a2250
bool AdjustBuildingYieldModifiersForDistrict::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    district = args.district;
    yield = args.yield;
    return district != -1 && yield != -1;
}

// Linux XP2 RVA 0x23a2350
bool AdjustBuildingYieldModifiersForDistrict::Apply(Record& city, std::span<const Id> indices) const {
    change_district_buildings(city, district, yield, amount, indices);
    return true;
}

// Linux XP2 RVA 0x23a2400
bool AdjustBuildingYieldModifiersForDistrict::Remove(Record& city, std::span<const Id> indices) const {
    change_district_buildings(city, district, yield, negate(amount), indices);
    return true;
}

// Linux XP2 RVA 0x23a25c0
bool AdjustCityAllYieldsChange::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2640
bool AdjustCityAllYieldsChange::Apply(Record& city, std::span<const Id> indices) const {
    const auto count = indices.empty() ? std::ssize(city.yields.value().rules.defs.yields) : std::ssize(indices);
    for (Id i = 0; i < count; ++i) {
        const auto yield = indices.empty() ? i : indices[i];
        if (yield != -1) city.ChangeYieldChange(yield, amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a26c0
bool AdjustCityAllYieldsChange::Remove(Record& city, std::span<const Id> indices) const {
    const auto count = indices.empty() ? std::ssize(city.yields.value().rules.defs.yields) : std::ssize(indices);
    for (Id i = 0; i < count; ++i) {
        const auto yield = indices.empty() ? i : indices[i];
        if (yield != -1) city.ChangeYieldChange(yield, negate(amount));
    }
    return true;
}

// Linux XP2 RVA 0x23a2830
bool AdjustCityAllowedIncomingRegionalStacking::Initialize(const Arguments& args) {
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23a28a0
bool AdjustCityAllowedIncomingRegionalStacking::Apply(Record& city) const {
    city.ChangeAllowIncomingRegionalStackingCount(yield, 1);
    return true;
}

// Linux XP2 RVA 0x23a28c0
bool AdjustCityAllowedIncomingRegionalStacking::Remove(Record& city) const {
    city.ChangeAllowIncomingRegionalStackingCount(yield, -1);
    return true;
}

// Linux XP2 RVA 0x23a4050
bool AdjustCityYieldPerPopulation::Initialize(const Arguments& args) {
    amount = static_cast<float>(args.amount_q8) / 256.0f;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23a4110
bool AdjustCityYieldPerPopulation::Apply(Record& city) const {
    city.ChangeExtraYieldPerPopulation(yield, population_q8(amount));
    return true;
}

// Linux XP2 RVA 0x23a4150
bool AdjustCityYieldPerPopulation::Remove(Record& city) const {
    city.ChangeExtraYieldPerPopulation(yield, population_q8(-amount));
    return true;
}

// Linux XP2 RVA 0x23a4c40
bool AdjustDistrictYieldBasedOnAppeal::Initialize(const Arguments& args) {
    yield = args.yield;
    minimum = args.required_appeal_q8 >> 8;
    tiles = args.tiles_required_q8 >> 8;
    amount = args.yield_change_q8 >> 8;
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x23a4e70
bool AdjustDistrictYieldBasedOnAppeal::Apply(plot_yield::CityState& city) const {
    if (district != -1 && minimum >= 0)
        city.AddDynamicAdjacencyBonus(district, -1, -1, false, minimum, false, yield, tiles, amount);
    return true;
}

// Linux XP2 RVA 0x23a4f20
bool AdjustDistrictYieldBasedOnAppeal::Remove(plot_yield::CityState& city) const {
    if (district != -1 && minimum >= 0)
        city.RemoveDynamicAdjacencyBonus(district, -1, -1, false, minimum, false, yield);
    return true;
}

// Linux XP2 RVA 0x23cf5f0
bool AdjustCityYieldFromPoweredBuilding::Initialize(const Arguments& args) {
    yield = args.yield;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf6b0
bool AdjustCityYieldFromPoweredBuilding::Apply(Record& city) const {
    city.ChangeYieldChangesBonusWithPowerModifier(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf6d0
bool AdjustCityYieldFromPoweredBuilding::Remove(Record& city) const {
    city.ChangeYieldChangesBonusWithPowerModifier(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cf830
bool AdjustCityYieldPerTerrainClassCities::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23cf8f0
bool AdjustCityYieldPerTerrainClassCities::Apply(Record& city) const {
    city.ChangeYieldPerTerrainClassCities(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf910
bool AdjustCityYieldPerTerrainClassCities::Remove(Record& city) const {
    city.ChangeYieldPerTerrainClassCities(yield, negate(amount));
    return true;
}

} // namespace c6::yield_effects

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldChange
// XP2 pending 0x2435930
c6::yield_effects::AdjustBuildingYieldChange::~AdjustBuildingYieldChange() {
    throw "TODO: reconstruct 0x2435930";
}
// XP2 pending 0x2575c70
c6::yield_effects::AdjustBuildingYieldChange::AdjustBuildingYieldChange() {
    throw "TODO: reconstruct 0x2575c70";
}
// XP2 pending 0x23a2010
const char * c6::yield_effects::AdjustBuildingYieldChange::GetTypeName() {
    throw "TODO: reconstruct 0x23a2010";
}
// XP2 pending 0x23a2020
void c6::yield_effects::AdjustBuildingYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldModifier
// XP2 pending 0x24310e0
c6::yield_effects::AdjustBuildingYieldModifier::~AdjustBuildingYieldModifier() {
    throw "TODO: reconstruct 0x24310e0";
}
// XP2 pending 0x246f6e0
c6::yield_effects::AdjustBuildingYieldModifier::AdjustBuildingYieldModifier() {
    throw "TODO: reconstruct 0x246f6e0";
}
// XP2 pending 0x2345690
const char * c6::yield_effects::AdjustBuildingYieldModifier::GetTypeName() {
    throw "TODO: reconstruct 0x2345690";
}
// XP2 pending 0x23456a0
void c6::yield_effects::AdjustBuildingYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23456a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict
// XP2 pending 0x2435950
c6::yield_effects::AdjustBuildingYieldModifiersForDistrict::~AdjustBuildingYieldModifiersForDistrict() {
    throw "TODO: reconstruct 0x2435950";
}
// XP2 pending 0x25761d0
c6::yield_effects::AdjustBuildingYieldModifiersForDistrict::AdjustBuildingYieldModifiersForDistrict() {
    throw "TODO: reconstruct 0x25761d0";
}
// XP2 pending 0x23a2230
const char * c6::yield_effects::AdjustBuildingYieldModifiersForDistrict::GetTypeName() {
    throw "TODO: reconstruct 0x23a2230";
}
// XP2 pending 0x23a2240
void c6::yield_effects::AdjustBuildingYieldModifiersForDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllYieldsChange
// XP2 pending 0x2435990
c6::yield_effects::AdjustCityAllYieldsChange::~AdjustCityAllYieldsChange() {
    throw "TODO: reconstruct 0x2435990";
}
// XP2 pending 0x2576c90
c6::yield_effects::AdjustCityAllYieldsChange::AdjustCityAllYieldsChange() {
    throw "TODO: reconstruct 0x2576c90";
}
// XP2 pending 0x23a25a0
const char * c6::yield_effects::AdjustCityAllYieldsChange::GetTypeName() {
    throw "TODO: reconstruct 0x23a25a0";
}
// XP2 pending 0x23a25b0
void c6::yield_effects::AdjustCityAllYieldsChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a25b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking
// XP2 pending 0x24359d0
c6::yield_effects::AdjustCityAllowedIncomingRegionalStacking::~AdjustCityAllowedIncomingRegionalStacking() {
    throw "TODO: reconstruct 0x24359d0";
}
// XP2 pending 0x2577750
c6::yield_effects::AdjustCityAllowedIncomingRegionalStacking::AdjustCityAllowedIncomingRegionalStacking() {
    throw "TODO: reconstruct 0x2577750";
}
// XP2 pending 0x23a2810
const char * c6::yield_effects::AdjustCityAllowedIncomingRegionalStacking::GetTypeName() {
    throw "TODO: reconstruct 0x23a2810";
}
// XP2 pending 0x23a2820
void c6::yield_effects::AdjustCityAllowedIncomingRegionalStacking::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldChange
// XP2 pending 0x2431640
c6::yield_effects::AdjustCityYieldChange::~AdjustCityYieldChange() {
    throw "TODO: reconstruct 0x2431640";
}
// XP2 pending 0x2431670
c6::yield_effects::AdjustCityYieldChange::~AdjustCityYieldChange() {
    throw "TODO: reconstruct 0x2431670";
}
// XP2 pending 0x247d130
c6::yield_effects::AdjustCityYieldChange::AdjustCityYieldChange() {
    throw "TODO: reconstruct 0x247d130";
}
// XP2 pending 0x2348db0
const char * c6::yield_effects::AdjustCityYieldChange::GetTypeName() {
    throw "TODO: reconstruct 0x2348db0";
}
// XP2 pending 0x2348dc0
void c6::yield_effects::AdjustCityYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2348dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldFromPoweredBuilding
// XP2 pending 0x2437790
c6::yield_effects::AdjustCityYieldFromPoweredBuilding::~AdjustCityYieldFromPoweredBuilding() {
    throw "TODO: reconstruct 0x2437790";
}
// XP2 pending 0x25ee520
c6::yield_effects::AdjustCityYieldFromPoweredBuilding::AdjustCityYieldFromPoweredBuilding() {
    throw "TODO: reconstruct 0x25ee520";
}
// XP2 pending 0x23cf5d0
const char * c6::yield_effects::AdjustCityYieldFromPoweredBuilding::GetTypeName() {
    throw "TODO: reconstruct 0x23cf5d0";
}
// XP2 pending 0x23cf5e0
void c6::yield_effects::AdjustCityYieldFromPoweredBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifierFromFaith
// XP2 pending 0x2431700
c6::yield_effects::AdjustCityYieldModifierFromFaith::~AdjustCityYieldModifierFromFaith() {
    throw "TODO: reconstruct 0x2431700";
}
// XP2 pending 0x247e230
c6::yield_effects::AdjustCityYieldModifierFromFaith::AdjustCityYieldModifierFromFaith() {
    throw "TODO: reconstruct 0x247e230";
}
// XP2 pending 0x2349470
const char * c6::yield_effects::AdjustCityYieldModifierFromFaith::GetTypeName() {
    throw "TODO: reconstruct 0x2349470";
}
// XP2 pending 0x2349480
void c6::yield_effects::AdjustCityYieldModifierFromFaith::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2349480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerDistrict
// XP2 pending 0x2431720
c6::yield_effects::AdjustCityYieldPerDistrict::~AdjustCityYieldPerDistrict() {
    throw "TODO: reconstruct 0x2431720";
}
// XP2 pending 0x247e790
c6::yield_effects::AdjustCityYieldPerDistrict::AdjustCityYieldPerDistrict() {
    throw "TODO: reconstruct 0x247e790";
}
// XP2 pending 0x2349590
const char * c6::yield_effects::AdjustCityYieldPerDistrict::GetTypeName() {
    throw "TODO: reconstruct 0x2349590";
}
// XP2 pending 0x23495a0
void c6::yield_effects::AdjustCityYieldPerDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23495a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerPopulation
// XP2 pending 0x2435cd0
c6::yield_effects::AdjustCityYieldPerPopulation::~AdjustCityYieldPerPopulation() {
    throw "TODO: reconstruct 0x2435cd0";
}
// XP2 pending 0x257f8d0
c6::yield_effects::AdjustCityYieldPerPopulation::AdjustCityYieldPerPopulation() {
    throw "TODO: reconstruct 0x257f8d0";
}
// XP2 pending 0x23a4030
const char * c6::yield_effects::AdjustCityYieldPerPopulation::GetTypeName() {
    throw "TODO: reconstruct 0x23a4030";
}
// XP2 pending 0x23a4040
void c6::yield_effects::AdjustCityYieldPerPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a4040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainClassCities
// XP2 pending 0x24377d0
c6::yield_effects::AdjustCityYieldPerTerrainClassCities::~AdjustCityYieldPerTerrainClassCities() {
    throw "TODO: reconstruct 0x24377d0";
}
// XP2 pending 0x25eefe0
c6::yield_effects::AdjustCityYieldPerTerrainClassCities::AdjustCityYieldPerTerrainClassCities() {
    throw "TODO: reconstruct 0x25eefe0";
}
// XP2 pending 0x23cf810
const char * c6::yield_effects::AdjustCityYieldPerTerrainClassCities::GetTypeName() {
    throw "TODO: reconstruct 0x23cf810";
}
// XP2 pending 0x23cf820
void c6::yield_effects::AdjustCityYieldPerTerrainClassCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainType
// XP2 pending 0x2431760
c6::yield_effects::AdjustCityYieldPerTerrainType::~AdjustCityYieldPerTerrainType() {
    throw "TODO: reconstruct 0x2431760";
}
// XP2 pending 0x247f2d0
c6::yield_effects::AdjustCityYieldPerTerrainType::AdjustCityYieldPerTerrainType() {
    throw "TODO: reconstruct 0x247f2d0";
}
// XP2 pending 0x2349840
const char * c6::yield_effects::AdjustCityYieldPerTerrainType::GetTypeName() {
    throw "TODO: reconstruct 0x2349840";
}
// XP2 pending 0x2349850
void c6::yield_effects::AdjustCityYieldPerTerrainType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2349850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictBaseYieldChange
// XP2 pending 0x24318a0
c6::yield_effects::AdjustDistrictBaseYieldChange::~AdjustDistrictBaseYieldChange() {
    throw "TODO: reconstruct 0x24318a0";
}
// XP2 pending 0x2481910
c6::yield_effects::AdjustDistrictBaseYieldChange::AdjustDistrictBaseYieldChange() {
    throw "TODO: reconstruct 0x2481910";
}
// XP2 pending 0x234a2a0
const char * c6::yield_effects::AdjustDistrictBaseYieldChange::GetTypeName() {
    throw "TODO: reconstruct 0x234a2a0";
}
// XP2 pending 0x234a2b0
void c6::yield_effects::AdjustDistrictBaseYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234a2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalYield
// XP2 pending 0x2431920
c6::yield_effects::AdjustDistrictExtraRegionalYield::~AdjustDistrictExtraRegionalYield() {
    throw "TODO: reconstruct 0x2431920";
}
// XP2 pending 0x2482e90
c6::yield_effects::AdjustDistrictExtraRegionalYield::AdjustDistrictExtraRegionalYield() {
    throw "TODO: reconstruct 0x2482e90";
}
// XP2 pending 0x234a660
const char * c6::yield_effects::AdjustDistrictExtraRegionalYield::GetTypeName() {
    throw "TODO: reconstruct 0x234a660";
}
// XP2 pending 0x234a670
void c6::yield_effects::AdjustDistrictExtraRegionalYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234a670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus
// XP2 pending 0x2431a00
c6::yield_effects::AdjustDistrictYieldBasedOnAdjacencyBonus::~AdjustDistrictYieldBasedOnAdjacencyBonus() {
    throw "TODO: reconstruct 0x2431a00";
}
// XP2 pending 0x2485430
c6::yield_effects::AdjustDistrictYieldBasedOnAdjacencyBonus::AdjustDistrictYieldBasedOnAdjacencyBonus() {
    throw "TODO: reconstruct 0x2485430";
}
// XP2 pending 0x234aeb0
const char * c6::yield_effects::AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeName() {
    throw "TODO: reconstruct 0x234aeb0";
}
// XP2 pending 0x234aec0
void c6::yield_effects::AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234aec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal
// XP2 pending 0x2435e00
c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::~AdjustDistrictYieldBasedOnAppeal() {
    throw "TODO: reconstruct 0x2435e00";
}
// XP2 pending 0x2435e30
c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::~AdjustDistrictYieldBasedOnAppeal() {
    throw "TODO: reconstruct 0x2435e30";
}
// XP2 pending 0x2582490
c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::AdjustDistrictYieldBasedOnAppeal() {
    throw "TODO: reconstruct 0x2582490";
}
// XP2 pending 0x23a4c20
const char * c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::GetTypeName() {
    throw "TODO: reconstruct 0x23a4c20";
}
// XP2 pending 0x23a4c30
void c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a4c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldChange
// XP2 pending 0x2431a20
c6::yield_effects::AdjustDistrictYieldChange::~AdjustDistrictYieldChange() {
    throw "TODO: reconstruct 0x2431a20";
}
// XP2 pending 0x2485990
c6::yield_effects::AdjustDistrictYieldChange::AdjustDistrictYieldChange() {
    throw "TODO: reconstruct 0x2485990";
}
// XP2 pending 0x234afc0
const char * c6::yield_effects::AdjustDistrictYieldChange::GetTypeName() {
    throw "TODO: reconstruct 0x234afc0";
}
// XP2 pending 0x234afd0
void c6::yield_effects::AdjustDistrictYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234afd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldModifier
// XP2 pending 0x2431a40
c6::yield_effects::AdjustDistrictYieldModifier::~AdjustDistrictYieldModifier() {
    throw "TODO: reconstruct 0x2431a40";
}
// XP2 pending 0x2485ef0
c6::yield_effects::AdjustDistrictYieldModifier::AdjustDistrictYieldModifier() {
    throw "TODO: reconstruct 0x2485ef0";
}
// XP2 pending 0x234b0e0
const char * c6::yield_effects::AdjustDistrictYieldModifier::GetTypeName() {
    throw "TODO: reconstruct 0x234b0e0";
}
// XP2 pending 0x234b0f0
void c6::yield_effects::AdjustDistrictYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234b0f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFollowerYieldModifier
// XP2 pending 0x2431c80
c6::yield_effects::AdjustFollowerYieldModifier::~AdjustFollowerYieldModifier() {
    throw "TODO: reconstruct 0x2431c80";
}
// XP2 pending 0x248a500
c6::yield_effects::AdjustFollowerYieldModifier::AdjustFollowerYieldModifier() {
    throw "TODO: reconstruct 0x248a500";
}
// XP2 pending 0x234c3e0
const char * c6::yield_effects::AdjustFollowerYieldModifier::GetTypeName() {
    throw "TODO: reconstruct 0x234c3e0";
}
// XP2 pending 0x234c3f0
void c6::yield_effects::AdjustFollowerYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234c3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChange
// XP2 pending 0x24326c0
c6::yield_effects::AdjustPlayerYieldChange::~AdjustPlayerYieldChange() {
    throw "TODO: reconstruct 0x24326c0";
}
// XP2 pending 0x24a4b50
c6::yield_effects::AdjustPlayerYieldChange::AdjustPlayerYieldChange() {
    throw "TODO: reconstruct 0x24a4b50";
}
// XP2 pending 0x2352520
const char * c6::yield_effects::AdjustPlayerYieldChange::GetTypeName() {
    throw "TODO: reconstruct 0x2352520";
}
// XP2 pending 0x2352530
void c6::yield_effects::AdjustPlayerYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2352530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustResourceYieldByCount
// XP2 pending 0x2432940
c6::yield_effects::AdjustResourceYieldByCount::~AdjustResourceYieldByCount() {
    throw "TODO: reconstruct 0x2432940";
}
// XP2 pending 0x24aa9c0
c6::yield_effects::AdjustResourceYieldByCount::AdjustResourceYieldByCount() {
    throw "TODO: reconstruct 0x24aa9c0";
}
// XP2 pending 0x2353da0
const char * c6::yield_effects::AdjustResourceYieldByCount::GetTypeName() {
    throw "TODO: reconstruct 0x2353da0";
}
// XP2 pending 0x2353db0
void c6::yield_effects::AdjustResourceYieldByCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2353db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderYieldChange
// XP2 pending 0x2433900
c6::yield_effects::AdjustWonderYieldChange::~AdjustWonderYieldChange() {
    throw "TODO: reconstruct 0x2433900";
}
// XP2 pending 0x24ce120
c6::yield_effects::AdjustWonderYieldChange::AdjustWonderYieldChange() {
    throw "TODO: reconstruct 0x24ce120";
}
// XP2 pending 0x235cc90
const char * c6::yield_effects::AdjustWonderYieldChange::GetTypeName() {
    throw "TODO: reconstruct 0x235cc90";
}
// XP2 pending 0x235cca0
void c6::yield_effects::AdjustWonderYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235cca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustYieldByNumberOfResources
// XP2 pending 0x2433920
c6::yield_effects::AdjustYieldByNumberOfResources::~AdjustYieldByNumberOfResources() {
    throw "TODO: reconstruct 0x2433920";
}
// XP2 pending 0x24ce680
c6::yield_effects::AdjustYieldByNumberOfResources::AdjustYieldByNumberOfResources() {
    throw "TODO: reconstruct 0x24ce680";
}
// XP2 pending 0x235cdb0
const char * c6::yield_effects::AdjustYieldByNumberOfResources::GetTypeName() {
    throw "TODO: reconstruct 0x235cdb0";
}
// XP2 pending 0x235cdc0
void c6::yield_effects::AdjustYieldByNumberOfResources::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235cdc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::CityAdjustBuildingFeatureYieldChange
// XP2 pending 0x2433b70
c6::yield_effects::CityAdjustBuildingFeatureYieldChange::~CityAdjustBuildingFeatureYieldChange() {
    throw "TODO: reconstruct 0x2433b70";
}
// XP2 pending 0x24d1a50
c6::yield_effects::CityAdjustBuildingFeatureYieldChange::CityAdjustBuildingFeatureYieldChange() {
    throw "TODO: reconstruct 0x24d1a50";
}
// XP2 pending 0x235e940
const char * c6::yield_effects::CityAdjustBuildingFeatureYieldChange::GetTypeName() {
    throw "TODO: reconstruct 0x235e940";
}
// XP2 pending 0x235e950
void c6::yield_effects::CityAdjustBuildingFeatureYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235e950";
}
#endif // XP2 scaffold
