#include "GameEffects/Effects/Yields.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <cmath>
#include <stdexcept>

namespace Simulation::YieldEffects {
namespace {

Id negate(Id value) {
    return static_cast<Id>(0u - static_cast<std::uint32_t>(value));
}

template<class Effect>
bool initialize_city_yields(Effect& effect, const GameEffects::EffectParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    GameEffects::ArgumentProcessor::ArgumentIndexList types;
    const auto end = args.GetDefinitionIndices("YieldType", GameCore::Definitions::GetYieldDefinitions(), types);
    effect.m_Yields.clear();
    effect.m_Yields.reserve(types.size());
    for (auto it = types.begin(); it != end; ++it)
        effect.m_Yields.push_back(GameCore::YieldTypes(*it));

    std::array<int, 32> amounts;
    const auto last = args.GetNumericValues("Amount", amounts);
    effect.m_Amounts.clear();
    effect.m_Amounts.reserve(amounts.size());
    for (auto it = amounts.begin(); it != last; ++it)
        effect.m_Amounts.push_back(GameCore::FixedPoint::AsInt(*it));
    return true;
}

Id build_building(const GameCore::City::Instance& city, Id type) {
    if (const auto* production = city.queue.effects.buildings) {
        if (production->player) return production->player->GetBuildBuilding(type);
        if (production->build_building) return production->build_building(type);
    }
    const auto& replacements = city.yields.value().build_building;
    const auto it = replacements.find(type);
    return it == replacements.end() ? type : it->second;
}

void change_district_buildings(GameCore::City::Instance& city, Id district, Id yield, Id delta, std::span<const Id> indices) {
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23456b0
bool AdjustBuildingYieldModifier::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    building = args.building;
    yield = args.yield;
    return building != -1 && yield != -1;
}

// Linux XP2 RVA 0x23457b0
bool AdjustBuildingYieldModifier::Apply(GameCore::City::Instance& city) const {
    city.yields.value().ChangeYieldModifier(building, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23457e0
bool AdjustBuildingYieldModifier::Remove(GameCore::City::Instance& city) const {
    city.yields.value().ChangeYieldModifier(building, yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x247d130
AdjustCityYieldChange::AdjustCityYieldChange() = default;

// Linux XP2 RVA 0x2348dd0
bool AdjustCityYieldChange::Initialize(const EffectParameters& parameters) {
    return Simulation::YieldEffects::initialize_city_yields(*this, parameters);
}

// Linux XP2 RVA 0x2348f30
bool AdjustCityYieldChange::Apply(CityReference city) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i)
        if (i < m_Amounts.size()) city->ChangeYieldChange(m_Yields[i], m_Amounts[i]);
    return true;
}

// Linux XP2 RVA 0x2348fc0
bool AdjustCityYieldChange::Remove(CityReference city) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i)
        if (i < m_Amounts.size()) city->ChangeYieldChange(m_Yields[i], Simulation::YieldEffects::negate(m_Amounts[i]));
    return true;
}

// Linux XP2 RVA 0x247dc90
AdjustCityYieldModifier::AdjustCityYieldModifier() = default;

// Linux XP2 RVA 0x23491f0
bool AdjustCityYieldModifier::Initialize(const EffectParameters& parameters) {
    return Simulation::YieldEffects::initialize_city_yields(*this, parameters);
}

// Linux XP2 RVA 0x2349350
bool AdjustCityYieldModifier::Apply(CityReference city) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i)
        if (i < m_Amounts.size()) city->ChangeYieldModifier(m_Yields[i], m_Amounts[i]);
    return true;
}

// Linux XP2 RVA 0x23493e0
bool AdjustCityYieldModifier::Remove(CityReference city) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i)
        if (i < m_Amounts.size()) city->ChangeYieldModifier(m_Yields[i], Simulation::YieldEffects::negate(m_Amounts[i]));
    return true;
}

// Linux XP2 RVA 0x2349490
bool AdjustCityYieldModifierFromFaith::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2349550
bool AdjustCityYieldModifierFromFaith::Apply(GameCore::City::Instance& city) const {
    city.ChangeYieldModifierFromFaithCity(yield, amount);
    return true;
}

// Linux XP2 RVA 0x2349570
bool AdjustCityYieldModifierFromFaith::Remove(GameCore::City::Instance& city) const {
    city.ChangeYieldModifierFromFaithCity(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23495b0
bool AdjustCityYieldPerDistrict::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2349670
bool AdjustCityYieldPerDistrict::Apply(GameCore::City::Instance& city) const {
    city.ChangeYieldPerDistrict(yield, amount);
    return true;
}

// Linux XP2 RVA 0x2349690
bool AdjustCityYieldPerDistrict::Remove(GameCore::City::Instance& city) const {
    city.ChangeYieldPerDistrict(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2349860
bool AdjustCityYieldPerTerrainType::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    terrain = args.terrain;
    return true;
}

// Linux XP2 RVA 0x2349950
bool AdjustCityYieldPerTerrainType::Apply(GameCore::City::Instance& city) const {
    city.yields.value().AddYieldPerTerrainType(terrain, yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2349990
bool AdjustCityYieldPerTerrainType::Remove(GameCore::City::Instance& city) const {
    city.yields.value().RemoveYieldPerTerrainType(terrain, yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x234a2c0
bool AdjustDistrictBaseYieldChange::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234a380
bool AdjustDistrictBaseYieldChange::Apply(Simulation::DistrictYields& district) const {
    district.ChangeBaseYieldChange(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234a3a0
bool AdjustDistrictBaseYieldChange::Remove(Simulation::DistrictYields& district) const {
    district.ChangeBaseYieldChange(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234a680
bool AdjustDistrictExtraRegionalYield::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234a740
bool AdjustDistrictExtraRegionalYield::Apply(Simulation::DistrictWork& district) const {
    district.ChangeExtraRegionalYield(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234a760
bool AdjustDistrictExtraRegionalYield::Remove(Simulation::DistrictWork& district) const {
    district.ChangeExtraRegionalYield(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234aed0
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Initialize(const Simulation::YieldEffects::Arguments& args) {
    source = args.yield_to_mirror;
    target = args.yield_to_grant;
    return true;
}

// Linux XP2 RVA 0x234af80
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Apply(Simulation::DistrictYields& district) const {
    district.AddYieldAdjacencyBonusMirror(source, target);
    return true;
}

// Linux XP2 RVA 0x234afa0
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Remove(Simulation::DistrictYields& district) const {
    district.RemoveYieldAdjacencyBonusMirror(source, target);
    return true;
}

// Linux XP2 RVA 0x234afe0
bool AdjustDistrictYieldChange::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234b0a0
bool AdjustDistrictYieldChange::Apply(Simulation::DistrictYields& district) const {
    district.ChangeYieldChange(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234b0c0
bool AdjustDistrictYieldChange::Remove(Simulation::DistrictYields& district) const {
    district.ChangeYieldChange(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234b100
bool AdjustDistrictYieldModifier::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234b1c0
bool AdjustDistrictYieldModifier::Apply(Simulation::DistrictYields& district) const {
    district.ChangeAdjacencyYieldModifier(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234b1e0
bool AdjustDistrictYieldModifier::Remove(Simulation::DistrictYields& district) const {
    district.ChangeAdjacencyYieldModifier(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c400
bool AdjustFollowerYieldModifier::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234c4c0
bool AdjustFollowerYieldModifier::Apply(GameCore::City::Instance& city) const {
    city.ChangeFollowerYieldModifier(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234c4e0
bool AdjustFollowerYieldModifier::Remove(GameCore::City::Instance& city) const {
    city.ChangeFollowerYieldModifier(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2352540
bool AdjustPlayerYieldChange::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2352600
bool AdjustPlayerYieldChange::Apply(GameCore::Player::Instance& player, const Simulation::PlotYield::YieldTypes& types) const {
    player.ChangeYieldRate(yield, amount, types);
    return true;
}

// Linux XP2 RVA 0x2352620
bool AdjustPlayerYieldChange::Remove(GameCore::Player::Instance& player, const Simulation::PlotYield::YieldTypes& types) const {
    player.ChangeYieldRate(yield, Simulation::YieldEffects::negate(amount), types);
    return true;
}

// Linux XP2 RVA 0x2353dc0
bool AdjustResourceYieldByCount::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2353e80
bool AdjustResourceYieldByCount::Apply(GameCore::City::Instance& city) const {
    city.resources.ChangeResourceYieldByCount(yield, amount);
    return true;
}

// Linux XP2 RVA 0x2353ea0
bool AdjustResourceYieldByCount::Remove(GameCore::City::Instance& city) const {
    city.resources.ChangeResourceYieldByCount(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x235ccb0
bool AdjustWonderYieldChange::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x235cd70
bool AdjustWonderYieldChange::Apply(GameCore::City::Instance& city) const {
    city.yields.value().ChangeWonderYieldChange(yield, amount);
    return true;
}

// Linux XP2 RVA 0x235cd90
bool AdjustWonderYieldChange::Remove(GameCore::City::Instance& city) const {
    city.yields.value().ChangeWonderYieldChange(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x235cdd0
bool AdjustYieldByNumberOfResources::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x235ce90
bool AdjustYieldByNumberOfResources::Apply(GameCore::City::Instance& city) const {
    city.resources.ChangeYieldByNumberOfResources(yield, amount);
    return true;
}

// Linux XP2 RVA 0x235ceb0
bool AdjustYieldByNumberOfResources::Remove(GameCore::City::Instance& city) const {
    city.resources.ChangeYieldByNumberOfResources(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x235e9f0
bool CityAdjustBuildingFeatureYieldChange::Initialize(const Simulation::YieldEffects::Arguments& args) {
    feature = args.feature;
    yield = args.yield;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235eae0
bool CityAdjustBuildingFeatureYieldChange::Apply(GameCore::City::Instance& city) const {
    city.yields.value().ChangeYieldChangeFromFeature(feature, yield, amount);
    return true;
}

// Linux XP2 RVA 0x235eb10
bool CityAdjustBuildingFeatureYieldChange::Remove(GameCore::City::Instance& city) const {
    city.yields.value().ChangeYieldChangeFromFeature(feature, yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a2030
bool AdjustBuildingYieldChange::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    building = args.building;
    yield = args.yield;
    city_states_only = args.city_states_only;
    return true;
}

// Linux XP2 RVA 0x23a2150
bool AdjustBuildingYieldChange::Apply(GameCore::City::Instance& city) {
    building = Simulation::YieldEffects::build_building(city, building);
    if (building != -1) {
        auto& rates = city.yields.value();
        if (city_states_only) rates.ChangeYieldChangeCityStates(building, yield, amount);
        else rates.ChangeYieldChange(building, yield, amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a21c0
bool AdjustBuildingYieldChange::Remove(GameCore::City::Instance& city) {
    building = Simulation::YieldEffects::build_building(city, building);
    if (building != -1) {
        auto& rates = city.yields.value();
        if (city_states_only) rates.ChangeYieldChangeCityStates(building, yield, Simulation::YieldEffects::negate(amount));
        else rates.ChangeYieldChange(building, yield, Simulation::YieldEffects::negate(amount));
    }
    return true;
}

// Linux XP2 RVA 0x23a2250
bool AdjustBuildingYieldModifiersForDistrict::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    district = args.district;
    yield = args.yield;
    return district != -1 && yield != -1;
}

// Linux XP2 RVA 0x23a2350
bool AdjustBuildingYieldModifiersForDistrict::Apply(GameCore::City::Instance& city, std::span<const Simulation::YieldEffects::Id> indices) const {
    Simulation::YieldEffects::change_district_buildings(city, district, yield, amount, indices);
    return true;
}

// Linux XP2 RVA 0x23a2400
bool AdjustBuildingYieldModifiersForDistrict::Remove(GameCore::City::Instance& city, std::span<const Simulation::YieldEffects::Id> indices) const {
    Simulation::YieldEffects::change_district_buildings(city, district, yield, Simulation::YieldEffects::negate(amount), indices);
    return true;
}

// Linux XP2 RVA 0x23a25c0
bool AdjustCityAllYieldsChange::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2640
bool AdjustCityAllYieldsChange::Apply(GameCore::City::Instance& city, std::span<const Simulation::YieldEffects::Id> indices) const {
    const auto count = indices.empty() ? std::ssize(city.yields.value().rules.defs.yields) : std::ssize(indices);
    for (Simulation::YieldEffects::Id i = 0; i < count; ++i) {
        const auto yield = indices.empty() ? i : indices[i];
        if (yield != -1) city.ChangeYieldChange(GameCore::YieldTypes(yield), amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a26c0
bool AdjustCityAllYieldsChange::Remove(GameCore::City::Instance& city, std::span<const Simulation::YieldEffects::Id> indices) const {
    const auto count = indices.empty() ? std::ssize(city.yields.value().rules.defs.yields) : std::ssize(indices);
    for (Simulation::YieldEffects::Id i = 0; i < count; ++i) {
        const auto yield = indices.empty() ? i : indices[i];
        if (yield != -1) city.ChangeYieldChange(GameCore::YieldTypes(yield), Simulation::YieldEffects::negate(amount));
    }
    return true;
}

// Linux XP2 RVA 0x23a2830
bool AdjustCityAllowedIncomingRegionalStacking::Initialize(const Simulation::YieldEffects::Arguments& args) {
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23a28a0
bool AdjustCityAllowedIncomingRegionalStacking::Apply(GameCore::City::Instance& city) const {
    city.ChangeAllowIncomingRegionalStackingCount(yield, 1);
    return true;
}

// Linux XP2 RVA 0x23a28c0
bool AdjustCityAllowedIncomingRegionalStacking::Remove(GameCore::City::Instance& city) const {
    city.ChangeAllowIncomingRegionalStackingCount(yield, -1);
    return true;
}

// Linux XP2 RVA 0x23a4050
bool AdjustCityYieldPerPopulation::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = static_cast<float>(args.amount_q8) / 256.0f;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23a4110
bool AdjustCityYieldPerPopulation::Apply(GameCore::City::Instance& city) const {
    city.ChangeExtraYieldPerPopulation(yield, Simulation::YieldEffects::population_q8(amount));
    return true;
}

// Linux XP2 RVA 0x23a4150
bool AdjustCityYieldPerPopulation::Remove(GameCore::City::Instance& city) const {
    city.ChangeExtraYieldPerPopulation(yield, Simulation::YieldEffects::population_q8(-amount));
    return true;
}

// Linux XP2 RVA 0x23a4c40
bool AdjustDistrictYieldBasedOnAppeal::Initialize(const Simulation::YieldEffects::Arguments& args) {
    description = args.description;
    yield = args.yield;
    minimum = args.required_appeal_q8 >> 8;
    tiles = args.tiles_required_q8 >> 8;
    amount = args.yield_change_q8 >> 8;
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x23a4e70
bool AdjustDistrictYieldBasedOnAppeal::Apply(Simulation::PlotYield::CityState& city) const {
    if (district != -1 && minimum >= 0)
        city.AddDynamicAdjacencyBonus(district, -1, -1, false, minimum, false, yield, tiles, amount);
    return true;
}

// Linux XP2 RVA 0x23a4f20
bool AdjustDistrictYieldBasedOnAppeal::Remove(Simulation::PlotYield::CityState& city) const {
    if (district != -1 && minimum >= 0)
        city.RemoveDynamicAdjacencyBonus(district, -1, -1, false, minimum, false, yield);
    return true;
}

// Linux XP2 RVA 0x23cf5f0
bool AdjustCityYieldFromPoweredBuilding::Initialize(const Simulation::YieldEffects::Arguments& args) {
    yield = args.yield;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf6b0
bool AdjustCityYieldFromPoweredBuilding::Apply(GameCore::City::Instance& city) const {
    city.ChangeYieldChangesBonusWithPowerModifier(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf6d0
bool AdjustCityYieldFromPoweredBuilding::Remove(GameCore::City::Instance& city) const {
    city.ChangeYieldChangesBonusWithPowerModifier(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cf830
bool AdjustCityYieldPerTerrainClassCities::Initialize(const Simulation::YieldEffects::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23cf8f0
bool AdjustCityYieldPerTerrainClassCities::Apply(GameCore::City::Instance& city) const {
    city.ChangeYieldPerTerrainClassCities(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf910
bool AdjustCityYieldPerTerrainClassCities::Remove(GameCore::City::Instance& city) const {
    city.ChangeYieldPerTerrainClassCities(yield, Simulation::YieldEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a2010
const char* AdjustBuildingYieldChange::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_CHANGE"; }

// Linux XP2 RVA 0x23a2020
void AdjustBuildingYieldChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2575c70
void AdjustBuildingYieldChange::Construct() {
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
    ::xp2::unimplemented(0x2575c70);
}

// Linux XP2 RVA 0x2345690
const char* AdjustBuildingYieldModifier::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23456a0
void AdjustBuildingYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246f6e0
void AdjustBuildingYieldModifier::Construct() {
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
    ::xp2::unimplemented(0x246f6e0);
}

// Linux XP2 RVA 0x23a2230
const char* AdjustBuildingYieldModifiersForDistrict::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT"; }

// Linux XP2 RVA 0x23a2240
void AdjustBuildingYieldModifiersForDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25761d0
void AdjustBuildingYieldModifiersForDistrict::Construct() {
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
    ::xp2::unimplemented(0x25761d0);
}

// Linux XP2 RVA 0x23a25a0
const char* AdjustCityAllYieldsChange::GetTypeName() { return "EFFECT_ADJUST_CITY_ALL_YIELDS_CHANGE"; }

// Linux XP2 RVA 0x23a25b0
void AdjustCityAllYieldsChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2576c90
void AdjustCityAllYieldsChange::Construct() {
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
    ::xp2::unimplemented(0x2576c90);
}

// Linux XP2 RVA 0x23a2810
const char* AdjustCityAllowedIncomingRegionalStacking::GetTypeName() { return "EFFECT_ADJUST_CITY_ALLOWED_INCOMING_REGIONAL_STACKING"; }

// Linux XP2 RVA 0x23a2820
void AdjustCityAllowedIncomingRegionalStacking::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2577750
void AdjustCityAllowedIncomingRegionalStacking::Construct() {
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
    ::xp2::unimplemented(0x2577750);
}

// Linux XP2 RVA 0x2348db0
const char* AdjustCityYieldChange::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_CHANGE"; }

// Linux XP2 RVA 0x2348dc0
void AdjustCityYieldChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23491d0
const char* AdjustCityYieldModifier::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23491e0
void AdjustCityYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf5d0
const char* AdjustCityYieldFromPoweredBuilding::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_FROM_POWERED_BUILDING"; }

// Linux XP2 RVA 0x23cf5e0
void AdjustCityYieldFromPoweredBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ee520
void AdjustCityYieldFromPoweredBuilding::Construct() {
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
    ::xp2::unimplemented(0x25ee520);
}

// Linux XP2 RVA 0x2349470
const char* AdjustCityYieldModifierFromFaith::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_MODIFIER_FROM_FAITH"; }

// Linux XP2 RVA 0x2349480
void AdjustCityYieldModifierFromFaith::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x247e230
void AdjustCityYieldModifierFromFaith::Construct() {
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
    ::xp2::unimplemented(0x247e230);
}

// Linux XP2 RVA 0x2349590
const char* AdjustCityYieldPerDistrict::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_DISTRICT"; }

// Linux XP2 RVA 0x23495a0
void AdjustCityYieldPerDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x247e790
void AdjustCityYieldPerDistrict::Construct() {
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
    ::xp2::unimplemented(0x247e790);
}

// Linux XP2 RVA 0x23a4030
const char* AdjustCityYieldPerPopulation::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_POPULATION"; }

// Linux XP2 RVA 0x23a4040
void AdjustCityYieldPerPopulation::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257f8d0
void AdjustCityYieldPerPopulation::Construct() {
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
    ::xp2::unimplemented(0x257f8d0);
}

// Linux XP2 RVA 0x23cf810
const char* AdjustCityYieldPerTerrainClassCities::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES"; }

// Linux XP2 RVA 0x23cf820
void AdjustCityYieldPerTerrainClassCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25eefe0
void AdjustCityYieldPerTerrainClassCities::Construct() {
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
    ::xp2::unimplemented(0x25eefe0);
}

// Linux XP2 RVA 0x2349840
const char* AdjustCityYieldPerTerrainType::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_TYPE"; }

// Linux XP2 RVA 0x2349850
void AdjustCityYieldPerTerrainType::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x247f2d0
void AdjustCityYieldPerTerrainType::Construct() {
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
    ::xp2::unimplemented(0x247f2d0);
}

// Linux XP2 RVA 0x234a2a0
const char* AdjustDistrictBaseYieldChange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE"; }

// Linux XP2 RVA 0x234a2b0
void AdjustDistrictBaseYieldChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2481910
void AdjustDistrictBaseYieldChange::Construct() {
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
    ::xp2::unimplemented(0x2481910);
}

// Linux XP2 RVA 0x234a660
const char* AdjustDistrictExtraRegionalYield::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_YIELD"; }

// Linux XP2 RVA 0x234a670
void AdjustDistrictExtraRegionalYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2482e90
void AdjustDistrictExtraRegionalYield::Construct() {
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
    ::xp2::unimplemented(0x2482e90);
}

// Linux XP2 RVA 0x234aeb0
const char* AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_ADJACENCY_BONUS"; }

// Linux XP2 RVA 0x234aec0
void AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2485430
void AdjustDistrictYieldBasedOnAdjacencyBonus::Construct() {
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
    ::xp2::unimplemented(0x2485430);
}

// Linux XP2 RVA 0x23a4c20
const char* AdjustDistrictYieldBasedOnAppeal::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_APPEAL"; }

// Linux XP2 RVA 0x23a4c30
void AdjustDistrictYieldBasedOnAppeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2582490
void AdjustDistrictYieldBasedOnAppeal::Construct() {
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
    ::xp2::unimplemented(0x2582490);
}

// Linux XP2 RVA 0x234afc0
const char* AdjustDistrictYieldChange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_CHANGE"; }

// Linux XP2 RVA 0x234afd0
void AdjustDistrictYieldChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2485990
void AdjustDistrictYieldChange::Construct() {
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
    ::xp2::unimplemented(0x2485990);
}

// Linux XP2 RVA 0x234b0e0
const char* AdjustDistrictYieldModifier::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234b0f0
void AdjustDistrictYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2485ef0
void AdjustDistrictYieldModifier::Construct() {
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
    ::xp2::unimplemented(0x2485ef0);
}

// Linux XP2 RVA 0x234c3e0
const char* AdjustFollowerYieldModifier::GetTypeName() { return "EFFECT_ADJUST_FOLLOWER_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234c3f0
void AdjustFollowerYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x248a500
void AdjustFollowerYieldModifier::Construct() {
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
    ::xp2::unimplemented(0x248a500);
}

// Linux XP2 RVA 0x2352520
const char* AdjustPlayerYieldChange::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE"; }

// Linux XP2 RVA 0x2352530
void AdjustPlayerYieldChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a4b50
void AdjustPlayerYieldChange::Construct() {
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
    ::xp2::unimplemented(0x24a4b50);
}

// Linux XP2 RVA 0x2353da0
const char* AdjustResourceYieldByCount::GetTypeName() { return "EFFECT_ADJUST_RESOURCE_YIELD_BY_COUNT"; }

// Linux XP2 RVA 0x2353db0
void AdjustResourceYieldByCount::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24aa9c0
void AdjustResourceYieldByCount::Construct() {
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
    ::xp2::unimplemented(0x24aa9c0);
}

// Linux XP2 RVA 0x235cc90
const char* AdjustWonderYieldChange::GetTypeName() { return "EFFECT_ADJUST_WONDER_YIELD_CHANGE"; }

// Linux XP2 RVA 0x235cca0
void AdjustWonderYieldChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ce120
void AdjustWonderYieldChange::Construct() {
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
    ::xp2::unimplemented(0x24ce120);
}

// Linux XP2 RVA 0x235cdb0
const char* AdjustYieldByNumberOfResources::GetTypeName() { return "EFFECT_ADJUST_YIELD_BY_NUMBER_OF_RESOURCES"; }

// Linux XP2 RVA 0x235cdc0
void AdjustYieldByNumberOfResources::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ce680
void AdjustYieldByNumberOfResources::Construct() {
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
    ::xp2::unimplemented(0x24ce680);
}

// Linux XP2 RVA 0x235e940
const char* CityAdjustBuildingFeatureYieldChange::GetTypeName() { return "EFFECT_ADJUST_BUILDING_FEATURE_YIELD_CHANGE"; }

// Linux XP2 RVA 0x235e950
void CityAdjustBuildingFeatureYieldChange::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("FeatureType")
        .ArgumentType("database")
        .DatabaseKind("KIND_FEATURE")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

// XP2 pending 0x24d1a50
void CityAdjustBuildingFeatureYieldChange::Construct() {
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
    ::xp2::unimplemented(0x24d1a50);
}

} // namespace GameEffects::Effects
