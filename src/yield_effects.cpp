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
    /* XP2 assembly
    0x2435930: push   rbx
    0x2435931: mov    rbx,rdi
    0x2435934: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435939: mov    rdi,rbx
    0x243593c: pop    rbx
    0x243593d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435930";
}
// XP2 pending 0x2575c70
c6::yield_effects::AdjustBuildingYieldChange::AdjustBuildingYieldChange() {
    /* XP2 assembly
    0x2575c70: push   rbx
    0x2575c71: mov    rbx,rdi
    0x2575c74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2575c79: mov    rax,QWORD PTR [rip+0x15a8b10]        # 3b1e790 <vtable for GameEffects::Effects::AdjustBuildingYieldChange+0xce578>
    0x2575c80: add    rax,0x10
    0x2575c84: mov    QWORD PTR [rbx],rax
    0x2575c87: pop    rbx
    0x2575c88: ret
    */
    throw "TODO: reconstruct 0x2575c70";
}
// XP2 pending 0x23a2010
const char * c6::yield_effects::AdjustBuildingYieldChange::GetTypeName() {
    /* XP2 assembly
    0x23a2010: lea    rax,[rip+0xa6fc39]        # 2e11c50 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a0>
    0x23a2017: ret
    */
    throw "TODO: reconstruct 0x23a2010";
}
// XP2 pending 0x23a2020
void c6::yield_effects::AdjustBuildingYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2020: ret
    */
    throw "TODO: reconstruct 0x23a2020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldModifier
// XP2 pending 0x24310e0
c6::yield_effects::AdjustBuildingYieldModifier::~AdjustBuildingYieldModifier() {
    /* XP2 assembly
    0x24310e0: push   rbx
    0x24310e1: mov    rbx,rdi
    0x24310e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24310e9: mov    rdi,rbx
    0x24310ec: pop    rbx
    0x24310ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24310e0";
}
// XP2 pending 0x246f6e0
c6::yield_effects::AdjustBuildingYieldModifier::AdjustBuildingYieldModifier() {
    /* XP2 assembly
    0x246f6e0: push   rbx
    0x246f6e1: mov    rbx,rdi
    0x246f6e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246f6e9: mov    rax,QWORD PTR [rip+0x16995f8]        # 3b08ce8 <vtable for GameEffects::Effects::AdjustBuildingYieldModifier+0xce730>
    0x246f6f0: add    rax,0x10
    0x246f6f4: mov    QWORD PTR [rbx],rax
    0x246f6f7: pop    rbx
    0x246f6f8: ret
    */
    throw "TODO: reconstruct 0x246f6e0";
}
// XP2 pending 0x2345690
const char * c6::yield_effects::AdjustBuildingYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x2345690: lea    rax,[rip+0xacc5dd]        # 2e11c74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c4>
    0x2345697: ret
    */
    throw "TODO: reconstruct 0x2345690";
}
// XP2 pending 0x23456a0
void c6::yield_effects::AdjustBuildingYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23456a0: ret
    */
    throw "TODO: reconstruct 0x23456a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict
// XP2 pending 0x2435950
c6::yield_effects::AdjustBuildingYieldModifiersForDistrict::~AdjustBuildingYieldModifiersForDistrict() {
    /* XP2 assembly
    0x2435950: push   rbx
    0x2435951: mov    rbx,rdi
    0x2435954: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435959: mov    rdi,rbx
    0x243595c: pop    rbx
    0x243595d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435950";
}
// XP2 pending 0x25761d0
c6::yield_effects::AdjustBuildingYieldModifiersForDistrict::AdjustBuildingYieldModifiersForDistrict() {
    /* XP2 assembly
    0x25761d0: push   rbx
    0x25761d1: mov    rbx,rdi
    0x25761d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25761d9: mov    rax,QWORD PTR [rip+0x1593a10]        # 3b09bf0 <vtable for GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict+0xb9938>
    0x25761e0: add    rax,0x10
    0x25761e4: mov    QWORD PTR [rbx],rax
    0x25761e7: pop    rbx
    0x25761e8: ret
    */
    throw "TODO: reconstruct 0x25761d0";
}
// XP2 pending 0x23a2230
const char * c6::yield_effects::AdjustBuildingYieldModifiersForDistrict::GetTypeName() {
    /* XP2 assembly
    0x23a2230: lea    rax,[rip+0xa6fa63]        # 2e11c9a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea>
    0x23a2237: ret
    */
    throw "TODO: reconstruct 0x23a2230";
}
// XP2 pending 0x23a2240
void c6::yield_effects::AdjustBuildingYieldModifiersForDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2240: ret
    */
    throw "TODO: reconstruct 0x23a2240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllYieldsChange
// XP2 pending 0x2435990
c6::yield_effects::AdjustCityAllYieldsChange::~AdjustCityAllYieldsChange() {
    /* XP2 assembly
    0x2435990: push   rbx
    0x2435991: mov    rbx,rdi
    0x2435994: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435999: mov    rdi,rbx
    0x243599c: pop    rbx
    0x243599d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435990";
}
// XP2 pending 0x2576c90
c6::yield_effects::AdjustCityAllYieldsChange::AdjustCityAllYieldsChange() {
    /* XP2 assembly
    0x2576c90: push   rbx
    0x2576c91: mov    rbx,rdi
    0x2576c94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2576c99: mov    rax,QWORD PTR [rip+0x15929c8]        # 3b09668 <vtable for GameEffects::Effects::AdjustCityAllYieldsChange+0xb9270>
    0x2576ca0: add    rax,0x10
    0x2576ca4: mov    QWORD PTR [rbx],rax
    0x2576ca7: pop    rbx
    0x2576ca8: ret
    */
    throw "TODO: reconstruct 0x2576c90";
}
// XP2 pending 0x23a25a0
const char * c6::yield_effects::AdjustCityAllYieldsChange::GetTypeName() {
    /* XP2 assembly
    0x23a25a0: lea    rax,[rip+0xafb7f4]        # 2e9dd9b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x866b>
    0x23a25a7: ret
    */
    throw "TODO: reconstruct 0x23a25a0";
}
// XP2 pending 0x23a25b0
void c6::yield_effects::AdjustCityAllYieldsChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a25b0: ret
    */
    throw "TODO: reconstruct 0x23a25b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking
// XP2 pending 0x24359d0
c6::yield_effects::AdjustCityAllowedIncomingRegionalStacking::~AdjustCityAllowedIncomingRegionalStacking() {
    /* XP2 assembly
    0x24359d0: push   rbx
    0x24359d1: mov    rbx,rdi
    0x24359d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24359d9: mov    rdi,rbx
    0x24359dc: pop    rbx
    0x24359dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24359d0";
}
// XP2 pending 0x2577750
c6::yield_effects::AdjustCityAllowedIncomingRegionalStacking::AdjustCityAllowedIncomingRegionalStacking() {
    /* XP2 assembly
    0x2577750: push   rbx
    0x2577751: mov    rbx,rdi
    0x2577754: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2577759: mov    rax,QWORD PTR [rip+0x1599030]        # 3b10790 <vtable for GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking+0xc0258>
    0x2577760: add    rax,0x10
    0x2577764: mov    QWORD PTR [rbx],rax
    0x2577767: pop    rbx
    0x2577768: ret
    */
    throw "TODO: reconstruct 0x2577750";
}
// XP2 pending 0x23a2810
const char * c6::yield_effects::AdjustCityAllowedIncomingRegionalStacking::GetTypeName() {
    /* XP2 assembly
    0x23a2810: lea    rax,[rip+0xafb5d0]        # 2e9dde7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x86b7>
    0x23a2817: ret
    */
    throw "TODO: reconstruct 0x23a2810";
}
// XP2 pending 0x23a2820
void c6::yield_effects::AdjustCityAllowedIncomingRegionalStacking::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2820: ret
    */
    throw "TODO: reconstruct 0x23a2820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldChange
// XP2 pending 0x2431640
c6::yield_effects::AdjustCityYieldChange::~AdjustCityYieldChange() {
    /* XP2 assembly
    0x2431640: push   rbx
    0x2431641: mov    rbx,rdi
    0x2431644: mov    rax,QWORD PTR [rip+0x16e7035]        # 3b18680 <vtable for GameEffects::Effects::AdjustCityYieldChange+0xdc7c8>
    0x243164b: add    rax,0x10
    0x243164f: mov    QWORD PTR [rbx],rax
    0x2431652: lea    rdi,[rbx+0x20]
    0x2431656: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243165b: lea    rdi,[rbx+0x8]
    0x243165f: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2431664: mov    rdi,rbx
    0x2431667: pop    rbx
    0x2431668: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2431640";
}
// XP2 pending 0x2431670
c6::yield_effects::AdjustCityYieldChange::~AdjustCityYieldChange() {
    /* XP2 assembly
    0x2431670: push   rbx
    0x2431671: mov    rbx,rdi
    0x2431674: call   1f73fb0 <GameEffects::Effects::AdjustCityYieldChange::~AdjustCityYieldChange()@plt>
    0x2431679: mov    rdi,rbx
    0x243167c: pop    rbx
    0x243167d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431670";
}
// XP2 pending 0x247d130
c6::yield_effects::AdjustCityYieldChange::AdjustCityYieldChange() {
    /* XP2 assembly
    0x247d130: push   r15
    0x247d132: push   r14
    0x247d134: push   rbx
    0x247d135: mov    rbx,rdi
    0x247d138: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247d13d: mov    rax,QWORD PTR [rip+0x169b53c]        # 3b18680 <vtable for GameEffects::Effects::AdjustCityYieldChange+0xdc7c8>
    0x247d144: add    rax,0x10
    0x247d148: mov    QWORD PTR [rbx],rax
    0x247d14b: lea    r14,[rbx+0x8]
    0x247d14f: mov    rdi,r14
    0x247d152: call   1e41870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x247d157: lea    rdi,[rbx+0x20]
    0x247d15b: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x247d160: pop    rbx
    0x247d161: pop    r14
    0x247d163: pop    r15
    0x247d165: ret
    0x247d166: mov    r15,rax
    0x247d169: mov    rdi,r14
    0x247d16c: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x247d171: jmp    247d176
    0x247d173: mov    r15,rax
    0x247d176: mov    rdi,rbx
    0x247d179: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x247d17e: mov    rdi,r15
    0x247d181: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247d130";
}
// XP2 pending 0x2348db0
const char * c6::yield_effects::AdjustCityYieldChange::GetTypeName() {
    /* XP2 assembly
    0x2348db0: lea    rax,[rip+0xac947a]        # 2e12231 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x781>
    0x2348db7: ret
    */
    throw "TODO: reconstruct 0x2348db0";
}
// XP2 pending 0x2348dc0
void c6::yield_effects::AdjustCityYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348dc0: ret
    */
    throw "TODO: reconstruct 0x2348dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldFromPoweredBuilding
// XP2 pending 0x2437790
c6::yield_effects::AdjustCityYieldFromPoweredBuilding::~AdjustCityYieldFromPoweredBuilding() {
    /* XP2 assembly
    0x2437790: push   rbx
    0x2437791: mov    rbx,rdi
    0x2437794: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437799: mov    rdi,rbx
    0x243779c: pop    rbx
    0x243779d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437790";
}
// XP2 pending 0x25ee520
c6::yield_effects::AdjustCityYieldFromPoweredBuilding::AdjustCityYieldFromPoweredBuilding() {
    /* XP2 assembly
    0x25ee520: push   rbx
    0x25ee521: mov    rbx,rdi
    0x25ee524: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ee529: mov    rax,QWORD PTR [rip+0x152b6e0]        # 3b19c10 <vtable for GameEffects::Effects::AdjustCityYieldFromPoweredBuilding+0xc0a18>
    0x25ee530: add    rax,0x10
    0x25ee534: mov    QWORD PTR [rbx],rax
    0x25ee537: pop    rbx
    0x25ee538: ret
    */
    throw "TODO: reconstruct 0x25ee520";
}
// XP2 pending 0x23cf5d0
const char * c6::yield_effects::AdjustCityYieldFromPoweredBuilding::GetTypeName() {
    /* XP2 assembly
    0x23cf5d0: lea    rax,[rip+0xad2f09]        # 2ea24e0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcdb0>
    0x23cf5d7: ret
    */
    throw "TODO: reconstruct 0x23cf5d0";
}
// XP2 pending 0x23cf5e0
void c6::yield_effects::AdjustCityYieldFromPoweredBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf5e0: ret
    */
    throw "TODO: reconstruct 0x23cf5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifierFromFaith
// XP2 pending 0x2431700
c6::yield_effects::AdjustCityYieldModifierFromFaith::~AdjustCityYieldModifierFromFaith() {
    /* XP2 assembly
    0x2431700: push   rbx
    0x2431701: mov    rbx,rdi
    0x2431704: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431709: mov    rdi,rbx
    0x243170c: pop    rbx
    0x243170d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431700";
}
// XP2 pending 0x247e230
c6::yield_effects::AdjustCityYieldModifierFromFaith::AdjustCityYieldModifierFromFaith() {
    /* XP2 assembly
    0x247e230: push   rbx
    0x247e231: mov    rbx,rdi
    0x247e234: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247e239: mov    rax,QWORD PTR [rip+0x169c8f0]        # 3b1ab30 <vtable for GameEffects::Effects::AdjustCityYieldModifierFromFaith+0xdea98>
    0x247e240: add    rax,0x10
    0x247e244: mov    QWORD PTR [rbx],rax
    0x247e247: pop    rbx
    0x247e248: ret
    */
    throw "TODO: reconstruct 0x247e230";
}
// XP2 pending 0x2349470
const char * c6::yield_effects::AdjustCityYieldModifierFromFaith::GetTypeName() {
    /* XP2 assembly
    0x2349470: lea    rax,[rip+0xb4e31d]        # 2e97794 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2064>
    0x2349477: ret
    */
    throw "TODO: reconstruct 0x2349470";
}
// XP2 pending 0x2349480
void c6::yield_effects::AdjustCityYieldModifierFromFaith::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349480: ret
    */
    throw "TODO: reconstruct 0x2349480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerDistrict
// XP2 pending 0x2431720
c6::yield_effects::AdjustCityYieldPerDistrict::~AdjustCityYieldPerDistrict() {
    /* XP2 assembly
    0x2431720: push   rbx
    0x2431721: mov    rbx,rdi
    0x2431724: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431729: mov    rdi,rbx
    0x243172c: pop    rbx
    0x243172d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431720";
}
// XP2 pending 0x247e790
c6::yield_effects::AdjustCityYieldPerDistrict::AdjustCityYieldPerDistrict() {
    /* XP2 assembly
    0x247e790: push   rbx
    0x247e791: mov    rbx,rdi
    0x247e794: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247e799: mov    rax,QWORD PTR [rip+0x169f190]        # 3b1d930 <vtable for GameEffects::Effects::AdjustCityYieldPerDistrict+0xe17f8>
    0x247e7a0: add    rax,0x10
    0x247e7a4: mov    QWORD PTR [rbx],rax
    0x247e7a7: pop    rbx
    0x247e7a8: ret
    */
    throw "TODO: reconstruct 0x247e790";
}
// XP2 pending 0x2349590
const char * c6::yield_effects::AdjustCityYieldPerDistrict::GetTypeName() {
    /* XP2 assembly
    0x2349590: lea    rax,[rip+0xac8cdc]        # 2e12273 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7c3>
    0x2349597: ret
    */
    throw "TODO: reconstruct 0x2349590";
}
// XP2 pending 0x23495a0
void c6::yield_effects::AdjustCityYieldPerDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23495a0: ret
    */
    throw "TODO: reconstruct 0x23495a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerPopulation
// XP2 pending 0x2435cd0
c6::yield_effects::AdjustCityYieldPerPopulation::~AdjustCityYieldPerPopulation() {
    /* XP2 assembly
    0x2435cd0: push   rbx
    0x2435cd1: mov    rbx,rdi
    0x2435cd4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435cd9: mov    rdi,rbx
    0x2435cdc: pop    rbx
    0x2435cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435cd0";
}
// XP2 pending 0x257f8d0
c6::yield_effects::AdjustCityYieldPerPopulation::AdjustCityYieldPerPopulation() {
    /* XP2 assembly
    0x257f8d0: push   rbx
    0x257f8d1: mov    rbx,rdi
    0x257f8d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257f8d9: mov    rax,QWORD PTR [rip+0x1587720]        # 3b07000 <vtable for GameEffects::Effects::AdjustCityYieldPerPopulation+0xb5bd8>
    0x257f8e0: add    rax,0x10
    0x257f8e4: mov    QWORD PTR [rbx],rax
    0x257f8e7: pop    rbx
    0x257f8e8: ret
    */
    throw "TODO: reconstruct 0x257f8d0";
}
// XP2 pending 0x23a4030
const char * c6::yield_effects::AdjustCityYieldPerPopulation::GetTypeName() {
    /* XP2 assembly
    0x23a4030: lea    rax,[rip+0xa6e262]        # 2e12299 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7e9>
    0x23a4037: ret
    */
    throw "TODO: reconstruct 0x23a4030";
}
// XP2 pending 0x23a4040
void c6::yield_effects::AdjustCityYieldPerPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4040: ret
    */
    throw "TODO: reconstruct 0x23a4040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainClassCities
// XP2 pending 0x24377d0
c6::yield_effects::AdjustCityYieldPerTerrainClassCities::~AdjustCityYieldPerTerrainClassCities() {
    /* XP2 assembly
    0x24377d0: push   rbx
    0x24377d1: mov    rbx,rdi
    0x24377d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24377d9: mov    rdi,rbx
    0x24377dc: pop    rbx
    0x24377dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24377d0";
}
// XP2 pending 0x25eefe0
c6::yield_effects::AdjustCityYieldPerTerrainClassCities::AdjustCityYieldPerTerrainClassCities() {
    /* XP2 assembly
    0x25eefe0: push   rbx
    0x25eefe1: mov    rbx,rdi
    0x25eefe4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eefe9: mov    rax,QWORD PTR [rip+0x1527220]        # 3b16210 <vtable for GameEffects::Effects::AdjustCityYieldPerTerrainClassCities+0xbced8>
    0x25eeff0: add    rax,0x10
    0x25eeff4: mov    QWORD PTR [rbx],rax
    0x25eeff7: pop    rbx
    0x25eeff8: ret
    */
    throw "TODO: reconstruct 0x25eefe0";
}
// XP2 pending 0x23cf810
const char * c6::yield_effects::AdjustCityYieldPerTerrainClassCities::GetTypeName() {
    /* XP2 assembly
    0x23cf810: lea    rax,[rip+0xad2d1b]        # 2ea2532 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce02>
    0x23cf817: ret
    */
    throw "TODO: reconstruct 0x23cf810";
}
// XP2 pending 0x23cf820
void c6::yield_effects::AdjustCityYieldPerTerrainClassCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf820: ret
    */
    throw "TODO: reconstruct 0x23cf820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainType
// XP2 pending 0x2431760
c6::yield_effects::AdjustCityYieldPerTerrainType::~AdjustCityYieldPerTerrainType() {
    /* XP2 assembly
    0x2431760: push   rbx
    0x2431761: mov    rbx,rdi
    0x2431764: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431769: mov    rdi,rbx
    0x243176c: pop    rbx
    0x243176d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431760";
}
// XP2 pending 0x247f2d0
c6::yield_effects::AdjustCityYieldPerTerrainType::AdjustCityYieldPerTerrainType() {
    /* XP2 assembly
    0x247f2d0: push   rbx
    0x247f2d1: mov    rbx,rdi
    0x247f2d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247f2d9: mov    rax,QWORD PTR [rip+0x169f778]        # 3b1ea58 <vtable for GameEffects::Effects::AdjustCityYieldPerTerrainType+0xe27e0>
    0x247f2e0: add    rax,0x10
    0x247f2e4: mov    QWORD PTR [rbx],rax
    0x247f2e7: add    rbx,0x10
    0x247f2eb: mov    rdi,rbx
    0x247f2ee: pop    rbx
    0x247f2ef: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x247f2d0";
}
// XP2 pending 0x2349840
const char * c6::yield_effects::AdjustCityYieldPerTerrainType::GetTypeName() {
    /* XP2 assembly
    0x2349840: lea    rax,[rip+0xb4dfab]        # 2e977f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x20c2>
    0x2349847: ret
    */
    throw "TODO: reconstruct 0x2349840";
}
// XP2 pending 0x2349850
void c6::yield_effects::AdjustCityYieldPerTerrainType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349850: ret
    */
    throw "TODO: reconstruct 0x2349850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictBaseYieldChange
// XP2 pending 0x24318a0
c6::yield_effects::AdjustDistrictBaseYieldChange::~AdjustDistrictBaseYieldChange() {
    /* XP2 assembly
    0x24318a0: push   rbx
    0x24318a1: mov    rbx,rdi
    0x24318a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24318a9: mov    rdi,rbx
    0x24318ac: pop    rbx
    0x24318ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24318a0";
}
// XP2 pending 0x2481910
c6::yield_effects::AdjustDistrictBaseYieldChange::AdjustDistrictBaseYieldChange() {
    /* XP2 assembly
    0x2481910: push   rbx
    0x2481911: mov    rbx,rdi
    0x2481914: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2481919: mov    rax,QWORD PTR [rip+0x169b398]        # 3b1ccb8 <vtable for GameEffects::Effects::AdjustDistrictBaseYieldChange+0xe05d0>
    0x2481920: add    rax,0x10
    0x2481924: mov    QWORD PTR [rbx],rax
    0x2481927: pop    rbx
    0x2481928: ret
    */
    throw "TODO: reconstruct 0x2481910";
}
// XP2 pending 0x234a2a0
const char * c6::yield_effects::AdjustDistrictBaseYieldChange::GetTypeName() {
    /* XP2 assembly
    0x234a2a0: lea    rax,[rip+0xac8188]        # 2e1242f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x97f>
    0x234a2a7: ret
    */
    throw "TODO: reconstruct 0x234a2a0";
}
// XP2 pending 0x234a2b0
void c6::yield_effects::AdjustDistrictBaseYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a2b0: ret
    */
    throw "TODO: reconstruct 0x234a2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalYield
// XP2 pending 0x2431920
c6::yield_effects::AdjustDistrictExtraRegionalYield::~AdjustDistrictExtraRegionalYield() {
    /* XP2 assembly
    0x2431920: push   rbx
    0x2431921: mov    rbx,rdi
    0x2431924: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431929: mov    rdi,rbx
    0x243192c: pop    rbx
    0x243192d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431920";
}
// XP2 pending 0x2482e90
c6::yield_effects::AdjustDistrictExtraRegionalYield::AdjustDistrictExtraRegionalYield() {
    /* XP2 assembly
    0x2482e90: push   rbx
    0x2482e91: mov    rbx,rdi
    0x2482e94: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2482e99: mov    rax,QWORD PTR [rip+0x1683aa0]        # 3b06940 <vtable for GameEffects::Effects::AdjustDistrictExtraRegionalYield+0xc9fd8>
    0x2482ea0: add    rax,0x10
    0x2482ea4: mov    QWORD PTR [rbx],rax
    0x2482ea7: pop    rbx
    0x2482ea8: ret
    */
    throw "TODO: reconstruct 0x2482e90";
}
// XP2 pending 0x234a660
const char * c6::yield_effects::AdjustDistrictExtraRegionalYield::GetTypeName() {
    /* XP2 assembly
    0x234a660: lea    rax,[rip+0xb4d2ee]        # 2e97955 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2225>
    0x234a667: ret
    */
    throw "TODO: reconstruct 0x234a660";
}
// XP2 pending 0x234a670
void c6::yield_effects::AdjustDistrictExtraRegionalYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a670: ret
    */
    throw "TODO: reconstruct 0x234a670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus
// XP2 pending 0x2431a00
c6::yield_effects::AdjustDistrictYieldBasedOnAdjacencyBonus::~AdjustDistrictYieldBasedOnAdjacencyBonus() {
    /* XP2 assembly
    0x2431a00: push   rbx
    0x2431a01: mov    rbx,rdi
    0x2431a04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a09: mov    rdi,rbx
    0x2431a0c: pop    rbx
    0x2431a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431a00";
}
// XP2 pending 0x2485430
c6::yield_effects::AdjustDistrictYieldBasedOnAdjacencyBonus::AdjustDistrictYieldBasedOnAdjacencyBonus() {
    /* XP2 assembly
    0x2485430: push   rbx
    0x2485431: mov    rbx,rdi
    0x2485434: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2485439: mov    rax,QWORD PTR [rip+0x168dfc8]        # 3b13408 <vtable for GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus+0xd6640>
    0x2485440: add    rax,0x10
    0x2485444: mov    QWORD PTR [rbx],rax
    0x2485447: pop    rbx
    0x2485448: ret
    */
    throw "TODO: reconstruct 0x2485430";
}
// XP2 pending 0x234aeb0
const char * c6::yield_effects::AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeName() {
    /* XP2 assembly
    0x234aeb0: lea    rax,[rip+0xb4cb66]        # 2e97a1d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x22ed>
    0x234aeb7: ret
    */
    throw "TODO: reconstruct 0x234aeb0";
}
// XP2 pending 0x234aec0
void c6::yield_effects::AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234aec0: ret
    */
    throw "TODO: reconstruct 0x234aec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal
// XP2 pending 0x2435e00
c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::~AdjustDistrictYieldBasedOnAppeal() {
    /* XP2 assembly
    0x2435e00: push   rbx
    0x2435e01: mov    rbx,rdi
    0x2435e04: mov    rax,QWORD PTR [rip+0x16d10cd]        # 3b06ed8 <vtable for GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal+0xb55c0>
    0x2435e0b: add    rax,0x10
    0x2435e0f: mov    QWORD PTR [rbx],rax
    0x2435e12: lea    rdi,[rbx+0x20]
    0x2435e16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2435e1b: mov    rdi,rbx
    0x2435e1e: pop    rbx
    0x2435e1f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2435e00";
}
// XP2 pending 0x2435e30
c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::~AdjustDistrictYieldBasedOnAppeal() {
    /* XP2 assembly
    0x2435e30: push   rbx
    0x2435e31: mov    rbx,rdi
    0x2435e34: call   1e1d050 <GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal::~AdjustDistrictYieldBasedOnAppeal()@plt>
    0x2435e39: mov    rdi,rbx
    0x2435e3c: pop    rbx
    0x2435e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435e30";
}
// XP2 pending 0x2582490
c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::AdjustDistrictYieldBasedOnAppeal() {
    /* XP2 assembly
    0x2582490: push   r14
    0x2582492: push   rbx
    0x2582493: push   rax
    0x2582494: mov    rbx,rdi
    0x2582497: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x258249c: mov    rax,QWORD PTR [rip+0x1584a35]        # 3b06ed8 <vtable for GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal+0xb55c0>
    0x25824a3: add    rax,0x10
    0x25824a7: mov    QWORD PTR [rbx],rax
    0x25824aa: lea    rdi,[rbx+0x20]
    0x25824ae: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x25824b3: add    rsp,0x8
    0x25824b7: pop    rbx
    0x25824b8: pop    r14
    0x25824ba: ret
    0x25824bb: mov    r14,rax
    0x25824be: mov    rdi,rbx
    0x25824c1: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x25824c6: mov    rdi,r14
    0x25824c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2582490";
}
// XP2 pending 0x23a4c20
const char * c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::GetTypeName() {
    /* XP2 assembly
    0x23a4c20: lea    rax,[rip+0xa6d7db]        # 2e12402 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x952>
    0x23a4c27: ret
    */
    throw "TODO: reconstruct 0x23a4c20";
}
// XP2 pending 0x23a4c30
void c6::yield_effects::AdjustDistrictYieldBasedOnAppeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4c30: ret
    */
    throw "TODO: reconstruct 0x23a4c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldChange
// XP2 pending 0x2431a20
c6::yield_effects::AdjustDistrictYieldChange::~AdjustDistrictYieldChange() {
    /* XP2 assembly
    0x2431a20: push   rbx
    0x2431a21: mov    rbx,rdi
    0x2431a24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a29: mov    rdi,rbx
    0x2431a2c: pop    rbx
    0x2431a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431a20";
}
// XP2 pending 0x2485990
c6::yield_effects::AdjustDistrictYieldChange::AdjustDistrictYieldChange() {
    /* XP2 assembly
    0x2485990: push   rbx
    0x2485991: mov    rbx,rdi
    0x2485994: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2485999: mov    rax,QWORD PTR [rip+0x16881e0]        # 3b0db80 <vtable for GameEffects::Effects::AdjustDistrictYieldChange+0xd0d18>
    0x24859a0: add    rax,0x10
    0x24859a4: mov    QWORD PTR [rbx],rax
    0x24859a7: pop    rbx
    0x24859a8: ret
    */
    throw "TODO: reconstruct 0x2485990";
}
// XP2 pending 0x234afc0
const char * c6::yield_effects::AdjustDistrictYieldChange::GetTypeName() {
    /* XP2 assembly
    0x234afc0: lea    rax,[rip+0xac7491]        # 2e12458 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9a8>
    0x234afc7: ret
    */
    throw "TODO: reconstruct 0x234afc0";
}
// XP2 pending 0x234afd0
void c6::yield_effects::AdjustDistrictYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234afd0: ret
    */
    throw "TODO: reconstruct 0x234afd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldModifier
// XP2 pending 0x2431a40
c6::yield_effects::AdjustDistrictYieldModifier::~AdjustDistrictYieldModifier() {
    /* XP2 assembly
    0x2431a40: push   rbx
    0x2431a41: mov    rbx,rdi
    0x2431a44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a49: mov    rdi,rbx
    0x2431a4c: pop    rbx
    0x2431a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431a40";
}
// XP2 pending 0x2485ef0
c6::yield_effects::AdjustDistrictYieldModifier::AdjustDistrictYieldModifier() {
    /* XP2 assembly
    0x2485ef0: push   rbx
    0x2485ef1: mov    rbx,rdi
    0x2485ef4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2485ef9: mov    rax,QWORD PTR [rip+0x16886f0]        # 3b0e5f0 <vtable for GameEffects::Effects::AdjustDistrictYieldModifier+0xd16e8>
    0x2485f00: add    rax,0x10
    0x2485f04: mov    QWORD PTR [rbx],rax
    0x2485f07: pop    rbx
    0x2485f08: ret
    */
    throw "TODO: reconstruct 0x2485ef0";
}
// XP2 pending 0x234b0e0
const char * c6::yield_effects::AdjustDistrictYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x234b0e0: lea    rax,[rip+0xac7395]        # 2e1247c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9cc>
    0x234b0e7: ret
    */
    throw "TODO: reconstruct 0x234b0e0";
}
// XP2 pending 0x234b0f0
void c6::yield_effects::AdjustDistrictYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b0f0: ret
    */
    throw "TODO: reconstruct 0x234b0f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFollowerYieldModifier
// XP2 pending 0x2431c80
c6::yield_effects::AdjustFollowerYieldModifier::~AdjustFollowerYieldModifier() {
    /* XP2 assembly
    0x2431c80: push   rbx
    0x2431c81: mov    rbx,rdi
    0x2431c84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431c89: mov    rdi,rbx
    0x2431c8c: pop    rbx
    0x2431c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431c80";
}
// XP2 pending 0x248a500
c6::yield_effects::AdjustFollowerYieldModifier::AdjustFollowerYieldModifier() {
    /* XP2 assembly
    0x248a500: push   rbx
    0x248a501: mov    rbx,rdi
    0x248a504: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x248a509: mov    rax,QWORD PTR [rip+0x1696ed0]        # 3b213e0 <vtable for GameEffects::Effects::AdjustFollowerYieldModifier+0xe3cd8>
    0x248a510: add    rax,0x10
    0x248a514: mov    QWORD PTR [rbx],rax
    0x248a517: pop    rbx
    0x248a518: ret
    */
    throw "TODO: reconstruct 0x248a500";
}
// XP2 pending 0x234c3e0
const char * c6::yield_effects::AdjustFollowerYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x234c3e0: lea    rax,[rip+0xb4b7ce]        # 2e97bb5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2485>
    0x234c3e7: ret
    */
    throw "TODO: reconstruct 0x234c3e0";
}
// XP2 pending 0x234c3f0
void c6::yield_effects::AdjustFollowerYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c3f0: ret
    */
    throw "TODO: reconstruct 0x234c3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChange
// XP2 pending 0x24326c0
c6::yield_effects::AdjustPlayerYieldChange::~AdjustPlayerYieldChange() {
    /* XP2 assembly
    0x24326c0: push   rbx
    0x24326c1: mov    rbx,rdi
    0x24326c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24326c9: mov    rdi,rbx
    0x24326cc: pop    rbx
    0x24326cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24326c0";
}
// XP2 pending 0x24a4b50
c6::yield_effects::AdjustPlayerYieldChange::AdjustPlayerYieldChange() {
    /* XP2 assembly
    0x24a4b50: push   rbx
    0x24a4b51: mov    rbx,rdi
    0x24a4b54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a4b59: mov    rax,QWORD PTR [rip+0x16773e8]        # 3b1bf48 <vtable for GameEffects::Effects::AdjustPlayerYieldChange+0xdb820>
    0x24a4b60: add    rax,0x10
    0x24a4b64: mov    QWORD PTR [rbx],rax
    0x24a4b67: pop    rbx
    0x24a4b68: ret
    */
    throw "TODO: reconstruct 0x24a4b50";
}
// XP2 pending 0x2352520
const char * c6::yield_effects::AdjustPlayerYieldChange::GetTypeName() {
    /* XP2 assembly
    0x2352520: lea    rax,[rip+0xac07ea]        # 2e12d11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1261>
    0x2352527: ret
    */
    throw "TODO: reconstruct 0x2352520";
}
// XP2 pending 0x2352530
void c6::yield_effects::AdjustPlayerYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352530: ret
    */
    throw "TODO: reconstruct 0x2352530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustResourceYieldByCount
// XP2 pending 0x2432940
c6::yield_effects::AdjustResourceYieldByCount::~AdjustResourceYieldByCount() {
    /* XP2 assembly
    0x2432940: push   rbx
    0x2432941: mov    rbx,rdi
    0x2432944: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432949: mov    rdi,rbx
    0x243294c: pop    rbx
    0x243294d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432940";
}
// XP2 pending 0x24aa9c0
c6::yield_effects::AdjustResourceYieldByCount::AdjustResourceYieldByCount() {
    /* XP2 assembly
    0x24aa9c0: push   rbx
    0x24aa9c1: mov    rbx,rdi
    0x24aa9c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24aa9c9: mov    rax,QWORD PTR [rip+0x166c720]        # 3b170f0 <vtable for GameEffects::Effects::AdjustResourceYieldByCount+0xd5f48>
    0x24aa9d0: add    rax,0x10
    0x24aa9d4: mov    QWORD PTR [rbx],rax
    0x24aa9d7: pop    rbx
    0x24aa9d8: ret
    */
    throw "TODO: reconstruct 0x24aa9c0";
}
// XP2 pending 0x2353da0
const char * c6::yield_effects::AdjustResourceYieldByCount::GetTypeName() {
    /* XP2 assembly
    0x2353da0: lea    rax,[rip+0xb44ae4]        # 2e9888b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x315b>
    0x2353da7: ret
    */
    throw "TODO: reconstruct 0x2353da0";
}
// XP2 pending 0x2353db0
void c6::yield_effects::AdjustResourceYieldByCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353db0: ret
    */
    throw "TODO: reconstruct 0x2353db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderYieldChange
// XP2 pending 0x2433900
c6::yield_effects::AdjustWonderYieldChange::~AdjustWonderYieldChange() {
    /* XP2 assembly
    0x2433900: push   rbx
    0x2433901: mov    rbx,rdi
    0x2433904: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433909: mov    rdi,rbx
    0x243390c: pop    rbx
    0x243390d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433900";
}
// XP2 pending 0x24ce120
c6::yield_effects::AdjustWonderYieldChange::AdjustWonderYieldChange() {
    /* XP2 assembly
    0x24ce120: push   rbx
    0x24ce121: mov    rbx,rdi
    0x24ce124: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ce129: mov    rax,QWORD PTR [rip+0x163fc40]        # 3b0dd70 <vtable for GameEffects::Effects::AdjustWonderYieldChange+0xc8a48>
    0x24ce130: add    rax,0x10
    0x24ce134: mov    QWORD PTR [rbx],rax
    0x24ce137: pop    rbx
    0x24ce138: ret
    */
    throw "TODO: reconstruct 0x24ce120";
}
// XP2 pending 0x235cc90
const char * c6::yield_effects::AdjustWonderYieldChange::GetTypeName() {
    /* XP2 assembly
    0x235cc90: lea    rax,[rip+0xb3ca5a]        # 2e996f1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fc1>
    0x235cc97: ret
    */
    throw "TODO: reconstruct 0x235cc90";
}
// XP2 pending 0x235cca0
void c6::yield_effects::AdjustWonderYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235cca0: ret
    */
    throw "TODO: reconstruct 0x235cca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustYieldByNumberOfResources
// XP2 pending 0x2433920
c6::yield_effects::AdjustYieldByNumberOfResources::~AdjustYieldByNumberOfResources() {
    /* XP2 assembly
    0x2433920: push   rbx
    0x2433921: mov    rbx,rdi
    0x2433924: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433929: mov    rdi,rbx
    0x243392c: pop    rbx
    0x243392d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433920";
}
// XP2 pending 0x24ce680
c6::yield_effects::AdjustYieldByNumberOfResources::AdjustYieldByNumberOfResources() {
    /* XP2 assembly
    0x24ce680: push   rbx
    0x24ce681: mov    rbx,rdi
    0x24ce684: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ce689: mov    rax,QWORD PTR [rip+0x163b8f8]        # 3b09f88 <vtable for GameEffects::Effects::AdjustYieldByNumberOfResources+0xc4bc0>
    0x24ce690: add    rax,0x10
    0x24ce694: mov    QWORD PTR [rbx],rax
    0x24ce697: pop    rbx
    0x24ce698: ret
    */
    throw "TODO: reconstruct 0x24ce680";
}
// XP2 pending 0x235cdb0
const char * c6::yield_effects::AdjustYieldByNumberOfResources::GetTypeName() {
    /* XP2 assembly
    0x235cdb0: lea    rax,[rip+0xb3c95c]        # 2e99713 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fe3>
    0x235cdb7: ret
    */
    throw "TODO: reconstruct 0x235cdb0";
}
// XP2 pending 0x235cdc0
void c6::yield_effects::AdjustYieldByNumberOfResources::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235cdc0: ret
    */
    throw "TODO: reconstruct 0x235cdc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::CityAdjustBuildingFeatureYieldChange
// XP2 pending 0x2433b70
c6::yield_effects::CityAdjustBuildingFeatureYieldChange::~CityAdjustBuildingFeatureYieldChange() {
    /* XP2 assembly
    0x2433b70: push   rbx
    0x2433b71: mov    rbx,rdi
    0x2433b74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433b79: mov    rdi,rbx
    0x2433b7c: pop    rbx
    0x2433b7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433b70";
}
// XP2 pending 0x24d1a50
c6::yield_effects::CityAdjustBuildingFeatureYieldChange::CityAdjustBuildingFeatureYieldChange() {
    /* XP2 assembly
    0x24d1a50: push   rbx
    0x24d1a51: mov    rbx,rdi
    0x24d1a54: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24d1a59: mov    rax,QWORD PTR [rip+0x164a3e8]        # 3b1be48 <vtable for GameEffects::Effects::CityAdjustBuildingFeatureYieldChange+0xd6468>
    0x24d1a60: add    rax,0x10
    0x24d1a64: mov    QWORD PTR [rbx],rax
    0x24d1a67: pop    rbx
    0x24d1a68: ret
    */
    throw "TODO: reconstruct 0x24d1a50";
}
// XP2 pending 0x235e940
const char * c6::yield_effects::CityAdjustBuildingFeatureYieldChange::GetTypeName() {
    /* XP2 assembly
    0x235e940: lea    rax,[rip+0xb3ae8f]        # 2e997d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40a6>
    0x235e947: ret
    */
    throw "TODO: reconstruct 0x235e940";
}
// XP2 pending 0x235e950
void c6::yield_effects::CityAdjustBuildingFeatureYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235e950: push   r14
    0x235e952: push   rbx
    0x235e953: push   rax
    0x235e954: mov    rbx,rdi
    0x235e957: lea    rsi,[rip+0xb3a258]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x235e95e: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235e963: lea    rsi,[rip+0xc21b82]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x235e96a: mov    rdi,rax
    0x235e96d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235e972: mov    rdi,rax
    0x235e975: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x235e97a: lea    rsi,[rip+0xc223c0]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x235e981: mov    rdi,rbx
    0x235e984: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235e989: lea    r14,[rip+0xb39d4d]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x235e990: mov    rdi,rax
    0x235e993: mov    rsi,r14
    0x235e996: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235e99b: lea    rsi,[rip+0xb3ae60]        # 2e99802 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40d2>
    0x235e9a2: mov    rdi,rax
    0x235e9a5: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x235e9aa: mov    rdi,rax
    0x235e9ad: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x235e9b2: lea    rsi,[rip+0xb3875b]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x235e9b9: mov    rdi,rbx
    0x235e9bc: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235e9c1: mov    rdi,rax
    0x235e9c4: mov    rsi,r14
    0x235e9c7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235e9cc: lea    rsi,[rip+0xb39d13]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x235e9d3: mov    rdi,rax
    0x235e9d6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x235e9db: mov    rdi,rax
    0x235e9de: add    rsp,0x8
    0x235e9e2: pop    rbx
    0x235e9e3: pop    r14
    0x235e9e5: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x235e950";
}
#endif // XP2 scaffold
