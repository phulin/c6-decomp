#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameEffects/Effects/Yields.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"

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

// The simulator keeps building adjustments on the parent city's yield view.
CityYields& edit_building_yields(GameCore::City::Instance& city) {
    return city.EditBuildings().EditCity().yields.value();
}

void change_district_buildings(GameCore::City::Instance& city, GameCore::DistrictTypes district,
                               GameCore::YieldTypes yield, int delta) {
    for (const auto& building : GameCore::Definitions::GetBuildingDefinitions()) {
        if (!building->GetPrereqDistrict()) continue;
        const auto* prereq = building->GetPrereqDistrictReference();
        if (!prereq || GameCore::DistrictTypes(prereq->GetCollectionIndex()) != district) continue;
        const int type = int(building->GetCollectionIndex());
        if (type != -1) edit_building_yields(city).ChangeYieldModifier(type, int(yield), delta);
    }
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x246f6e0
AdjustBuildingYieldModifier::AdjustBuildingYieldModifier() = default;

// Linux XP2 RVA 0x23456b0
bool AdjustBuildingYieldModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Building = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType",
        GameCore::Definitions::GetBuildingDefinitions(), -1));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return int(m_Building) != -1 && int(m_Yield) != -1;
}

// Linux XP2 RVA 0x23457b0
bool AdjustBuildingYieldModifier::Apply(CityReference city) {
    auto& rates = Simulation::YieldEffects::edit_building_yields(*city);
    rates.ChangeYieldModifier(int(m_Building), int(m_Yield), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23457e0
bool AdjustBuildingYieldModifier::Remove(CityReference city) {
    auto& rates = Simulation::YieldEffects::edit_building_yields(*city);
    rates.ChangeYieldModifier(int(m_Building), int(m_Yield), Simulation::YieldEffects::negate(m_Amount));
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

// Linux XP2 RVA 0x247e230
AdjustCityYieldModifierFromFaith::AdjustCityYieldModifierFromFaith() = default;

// Linux XP2 RVA 0x2349490
bool AdjustCityYieldModifierFromFaith::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2349550
bool AdjustCityYieldModifierFromFaith::Apply(CityReference city) {
    city->ChangeYieldModifierFromFaithCity(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2349570
bool AdjustCityYieldModifierFromFaith::Remove(CityReference city) {
    city->ChangeYieldModifierFromFaithCity(m_YieldType, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x247e790
AdjustCityYieldPerDistrict::AdjustCityYieldPerDistrict() = default;

// Linux XP2 RVA 0x23495b0
bool AdjustCityYieldPerDistrict::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2349670
bool AdjustCityYieldPerDistrict::Apply(CityReference city) {
    city->ChangeYieldPerDistrict(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2349690
bool AdjustCityYieldPerDistrict::Remove(CityReference city) {
    city->ChangeYieldPerDistrict(m_Yield, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x2349860
bool AdjustCityYieldPerTerrainType::Initialize(const Simulation::YieldEffects::Arguments& args) {
    m_Amount.SetRaw(args.amount_q8);
    m_Yield = GameCore::YieldTypes(args.yield);
    m_Terrain = GameCore::TerrainTypes(args.terrain);
    return true;
}

// Linux XP2 RVA 0x2349950
bool AdjustCityYieldPerTerrainType::Apply(CityReference city) {
    city->AddYieldPerTerrainType(m_Terrain, m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2349990
bool AdjustCityYieldPerTerrainType::Remove(CityReference city) {
    city->RemoveYieldPerTerrainType(m_Terrain, m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2481910
AdjustDistrictBaseYieldChange::AdjustDistrictBaseYieldChange() = default;

// Linux XP2 RVA 0x234a2c0
bool AdjustDistrictBaseYieldChange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234a380
bool AdjustDistrictBaseYieldChange::Apply(DistrictReference district) {
    district->ChangeBaseYieldChange(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a3a0
bool AdjustDistrictBaseYieldChange::Remove(DistrictReference district) {
    district->ChangeBaseYieldChange(m_Yield, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x2482e90
AdjustDistrictExtraRegionalYield::AdjustDistrictExtraRegionalYield() = default;

// Linux XP2 RVA 0x234a680
bool AdjustDistrictExtraRegionalYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234a740
bool AdjustDistrictExtraRegionalYield::Apply(DistrictReference district) {
    district->ChangeExtraRegionalYield(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a760
bool AdjustDistrictExtraRegionalYield::Remove(DistrictReference district) {
    district->ChangeExtraRegionalYield(m_YieldType, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x2485430
AdjustDistrictYieldBasedOnAdjacencyBonus::AdjustDistrictYieldBasedOnAdjacencyBonus() = default;

// Linux XP2 RVA 0x234aed0
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_YieldToMirror = GameCore::YieldTypes(args.GetDefinitionIndex("YieldTypeToMirror",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    m_YieldToGrant = GameCore::YieldTypes(args.GetDefinitionIndex("YieldTypeToGrant",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234af80
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Apply(DistrictReference district) {
    district->AddYieldAdjacencyBonusMirror(m_YieldToMirror, m_YieldToGrant);
    return true;
}

// Linux XP2 RVA 0x234afa0
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Remove(DistrictReference district) {
    district->RemoveYieldAdjacencyBonusMirror(m_YieldToMirror, m_YieldToGrant);
    return true;
}

// Linux XP2 RVA 0x2485990
AdjustDistrictYieldChange::AdjustDistrictYieldChange() = default;

// Linux XP2 RVA 0x234afe0
bool AdjustDistrictYieldChange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234b0a0
bool AdjustDistrictYieldChange::Apply(DistrictReference district) {
    district->ChangeYieldChange(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234b0c0
bool AdjustDistrictYieldChange::Remove(DistrictReference district) {
    district->ChangeYieldChange(m_Yield, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x2485ef0
AdjustDistrictYieldModifier::AdjustDistrictYieldModifier() = default;

// Linux XP2 RVA 0x234b100
bool AdjustDistrictYieldModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234b1c0
bool AdjustDistrictYieldModifier::Apply(DistrictReference district) {
    district->ChangeAdjacencyYieldModifier(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234b1e0
bool AdjustDistrictYieldModifier::Remove(DistrictReference district) {
    district->ChangeAdjacencyYieldModifier(m_Yield, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x248a500
AdjustFollowerYieldModifier::AdjustFollowerYieldModifier() = default;

// Linux XP2 RVA 0x234c400
bool AdjustFollowerYieldModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234c4c0
bool AdjustFollowerYieldModifier::Apply(CityReference city) {
    city->ChangeFollowerYieldModifier(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c4e0
bool AdjustFollowerYieldModifier::Remove(CityReference city) {
    city->ChangeFollowerYieldModifier(m_Yield, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x24a4b50
AdjustPlayerYieldChange::AdjustPlayerYieldChange() = default;

// Linux XP2 RVA 0x2352540
bool AdjustPlayerYieldChange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2352600
bool AdjustPlayerYieldChange::Apply(PlayerReference player) {
    player->ChangeYieldRate(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2352620
bool AdjustPlayerYieldChange::Remove(PlayerReference player) {
    player->ChangeYieldRate(m_Yield, int(0u - unsigned(m_Amount)));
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

// Linux XP2 RVA 0x24ce120
AdjustWonderYieldChange::AdjustWonderYieldChange() = default;

// Linux XP2 RVA 0x235ccb0
bool AdjustWonderYieldChange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x235cd70
bool AdjustWonderYieldChange::Apply(CityReference city) {
    auto& rates = Simulation::YieldEffects::edit_building_yields(*city);
    rates.ChangeWonderYieldChange(int(m_Yield), m_Amount);
    return true;
}

// Linux XP2 RVA 0x235cd90
bool AdjustWonderYieldChange::Remove(CityReference city) {
    auto& rates = Simulation::YieldEffects::edit_building_yields(*city);
    rates.ChangeWonderYieldChange(int(m_Yield), Simulation::YieldEffects::negate(m_Amount));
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

// Linux XP2 RVA 0x2575c70
AdjustBuildingYieldChange::AdjustBuildingYieldChange() = default;

// Linux XP2 RVA 0x23a2030
bool AdjustBuildingYieldChange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Building = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType",
        GameCore::Definitions::GetBuildingDefinitions(), -1));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    m_bCityStatesOnly = args.GetBooleanValue("CityStatesOnly", false);
    return true;
}

// Linux XP2 RVA 0x23a2150
bool AdjustBuildingYieldChange::Apply(CityReference city) {
    m_Building = GameCore::BuildingTypes(Simulation::YieldEffects::build_building(*city, int(m_Building)));
    if (int(m_Building) != -1) {
        auto& rates = Simulation::YieldEffects::edit_building_yields(*city);
        if (m_bCityStatesOnly) rates.ChangeYieldChangeCityStates(int(m_Building), int(m_Yield), m_Amount);
        else rates.ChangeYieldChange(int(m_Building), int(m_Yield), m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a21c0
bool AdjustBuildingYieldChange::Remove(CityReference city) {
    m_Building = GameCore::BuildingTypes(Simulation::YieldEffects::build_building(*city, int(m_Building)));
    if (int(m_Building) != -1) {
        auto& rates = Simulation::YieldEffects::edit_building_yields(*city);
        const int delta = Simulation::YieldEffects::negate(m_Amount);
        if (m_bCityStatesOnly) rates.ChangeYieldChangeCityStates(int(m_Building), int(m_Yield), delta);
        else rates.ChangeYieldChange(int(m_Building), int(m_Yield), delta);
    }
    return true;
}

// Linux XP2 RVA 0x25761d0
AdjustBuildingYieldModifiersForDistrict::AdjustBuildingYieldModifiersForDistrict() = default;

// Linux XP2 RVA 0x23a2250
bool AdjustBuildingYieldModifiersForDistrict::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_District = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType",
        GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return int(m_District) != -1 && int(m_Yield) != -1;
}

// Linux XP2 RVA 0x23a2350
bool AdjustBuildingYieldModifiersForDistrict::Apply(CityReference city) {
    Simulation::YieldEffects::change_district_buildings(*city, m_District, m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2400
bool AdjustBuildingYieldModifiersForDistrict::Remove(CityReference city) {
    Simulation::YieldEffects::change_district_buildings(*city, m_District, m_Yield, Simulation::YieldEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2576c90
AdjustCityAllYieldsChange::AdjustCityAllYieldsChange() = default;

// Linux XP2 RVA 0x23a25c0
bool AdjustCityAllYieldsChange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a2640
bool AdjustCityAllYieldsChange::Apply(CityReference city) {
    for (const auto& row : GameCore::Definitions::GetYieldDefinitions()) {
        const auto yield = GameCore::YieldTypes(row->GetCollectionIndex());
        if (int(yield) != -1) city->ChangeYieldChange(yield, m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a26c0
bool AdjustCityAllYieldsChange::Remove(CityReference city) {
    for (const auto& row : GameCore::Definitions::GetYieldDefinitions()) {
        const auto yield = GameCore::YieldTypes(row->GetCollectionIndex());
        if (int(yield) != -1) city->ChangeYieldChange(yield, Simulation::YieldEffects::negate(m_Amount));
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

// Linux XP2 RVA 0x257f8d0
AdjustCityYieldPerPopulation::AdjustCityYieldPerPopulation() = default;

// Linux XP2 RVA 0x23a4050
bool AdjustCityYieldPerPopulation::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0)).AsFloat();
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23a4110
bool AdjustCityYieldPerPopulation::Apply(CityReference city) {
    city->ChangeExtraYieldPerPopulation(int(m_Yield), GameCore::FixedPoint(m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x23a4150
bool AdjustCityYieldPerPopulation::Remove(CityReference city) {
    city->ChangeExtraYieldPerPopulation(int(m_Yield), GameCore::FixedPoint(-m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x23a4c40
bool AdjustDistrictYieldBasedOnAppeal::Initialize(const Simulation::YieldEffects::Arguments& args) {
    m_Yield = GameCore::YieldTypes(args.yield);
    m_iRequiredAppeal = GameCore::FixedPoint::AsInt(args.required_appeal_q8);
    m_iTilesRequired = GameCore::FixedPoint::AsInt(args.tiles_required_q8);
    m_iYieldChange = GameCore::FixedPoint::AsInt(args.yield_change_q8);
    m_District = GameCore::DistrictTypes(args.district);
    m_Description = GameCore::LocalizationString(args.description.c_str());
    return true;
}

// Linux XP2 RVA 0x23a4e70
bool AdjustDistrictYieldBasedOnAppeal::Apply(CityReference city) {
    if (m_District != GameCore::DistrictTypes(-1) && m_iRequiredAppeal >= 0)
        city->AddDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1),
            false, m_iRequiredAppeal, false, m_Yield, m_iTilesRequired, m_iYieldChange, m_Description);
    return true;
}

// Linux XP2 RVA 0x23a4f20
bool AdjustDistrictYieldBasedOnAppeal::Remove(CityReference city) {
    if (m_District != GameCore::DistrictTypes(-1) && m_iRequiredAppeal >= 0)
        city->RemoveDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1),
            false, m_iRequiredAppeal, false, m_Yield);
    return true;
}

// Linux XP2 RVA 0x25ee520
AdjustCityYieldFromPoweredBuilding::AdjustCityYieldFromPoweredBuilding() = default;

// Linux XP2 RVA 0x23cf5f0
bool AdjustCityYieldFromPoweredBuilding::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cf6b0
bool AdjustCityYieldFromPoweredBuilding::Apply(CityReference city) {
    city->ChangeYieldChangesBonusWithPowerModifier(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cf6d0
bool AdjustCityYieldFromPoweredBuilding::Remove(CityReference city) {
    city->ChangeYieldChangesBonusWithPowerModifier(m_Yield, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x25eefe0
AdjustCityYieldPerTerrainClassCities::AdjustCityYieldPerTerrainClassCities() = default;

// Linux XP2 RVA 0x23cf830
bool AdjustCityYieldPerTerrainClassCities::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23cf8f0
bool AdjustCityYieldPerTerrainClassCities::Apply(CityReference city) {
    city->ChangeYieldPerTerrainClassCities(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cf910
bool AdjustCityYieldPerTerrainClassCities::Remove(CityReference city) {
    city->ChangeYieldPerTerrainClassCities(m_Yield, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x23a2010
const char* AdjustBuildingYieldChange::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_CHANGE"; }

// Linux XP2 RVA 0x23a2020
void AdjustBuildingYieldChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2345690
const char* AdjustBuildingYieldModifier::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23456a0
void AdjustBuildingYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a2230
const char* AdjustBuildingYieldModifiersForDistrict::GetTypeName() { return "EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT"; }

// Linux XP2 RVA 0x23a2240
void AdjustBuildingYieldModifiersForDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a25a0
const char* AdjustCityAllYieldsChange::GetTypeName() { return "EFFECT_ADJUST_CITY_ALL_YIELDS_CHANGE"; }

// Linux XP2 RVA 0x23a25b0
void AdjustCityAllYieldsChange::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2349470
const char* AdjustCityYieldModifierFromFaith::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_MODIFIER_FROM_FAITH"; }

// Linux XP2 RVA 0x2349480
void AdjustCityYieldModifierFromFaith::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2349590
const char* AdjustCityYieldPerDistrict::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_DISTRICT"; }

// Linux XP2 RVA 0x23495a0
void AdjustCityYieldPerDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a4030
const char* AdjustCityYieldPerPopulation::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_POPULATION"; }

// Linux XP2 RVA 0x23a4040
void AdjustCityYieldPerPopulation::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf810
const char* AdjustCityYieldPerTerrainClassCities::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES"; }

// Linux XP2 RVA 0x23cf820
void AdjustCityYieldPerTerrainClassCities::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234a660
const char* AdjustDistrictExtraRegionalYield::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_YIELD"; }

// Linux XP2 RVA 0x234a670
void AdjustDistrictExtraRegionalYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234aeb0
const char* AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_ADJACENCY_BONUS"; }

// Linux XP2 RVA 0x234aec0
void AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234b0e0
const char* AdjustDistrictYieldModifier::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234b0f0
void AdjustDistrictYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234c3e0
const char* AdjustFollowerYieldModifier::GetTypeName() { return "EFFECT_ADJUST_FOLLOWER_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234c3f0
void AdjustFollowerYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2352520
const char* AdjustPlayerYieldChange::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE"; }

// Linux XP2 RVA 0x2352530
void AdjustPlayerYieldChange::GetTypeInfo(GameEffects::TypeInfo&) {}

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
