#include "GameCore/City/BuildingProduction.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameEffects/Effects/Purchase.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/CityOwner.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

namespace Simulation::PurchaseEffects {
namespace {

Int negate(Int amount) { return static_cast<Int>(0u - static_cast<std::uint32_t>(amount)); }

void change_building(GameEffects::CityReference city, GameCore::BuildingTypes type, int amount) {
    if (city->GetOwner() == -1) return;
    const auto* cities = Modifiers::CityEffectOwner(city->GetOwner()).GetCities();
    if (!cities || !cities->production) throw std::logic_error("missing building purchase roster");
    const auto index = cities->production->GetBuildBuilding(static_cast<int>(type));
    if (index != -1) city->EditGold().ChangeBuildingCostModifier(index, amount);
}

bool change_units(GameEffects::CityReference city, std::span<const GameCore::UnitTypes> units,
                  std::span<const int> amounts, bool remove) {
    if (amounts.empty()) return false;
    const auto& owner = Modifiers::CityEffectOwner(city->GetOwner());
    for (std::size_t i = 0; i < units.size(); ++i) {
        const auto* replacements = owner.GetUnits();
        if (!replacements) throw std::logic_error("missing unit purchase roster");
        const auto index = replacements->GetBuildUnit(static_cast<int>(units[i]));
        if (index == -1) continue;
        const auto amount = amounts[i < amounts.size() ? i : 0];
        city->EditGold().ChangeUnitCostModifier(index, remove ? negate(amount) : amount);
    }
    return true;
}

void change_domain(GameEffects::CityReference city, const std::string& domain, bool civilians, int amount) {
    for (const auto& unit : GameCore::Definitions::GetUnitDefinitions()) {
        const int index = unit->GetCollectionIndex();
        if (index == -1) continue;
        const auto* name = unit->GetDomain();
        if (!name || (domain != name && !domain.empty() && domain != "DOMAIN_ALL")) continue;
        if (Harvest::NameToFormationClassType(unit->GetFormationClassHash()) == 2 && !civilians) continue;
        city->EditGold().ChangeUnitCostModifier(index, amount);
    }
}

void change_buildings(GameEffects::CityReference city, int amount) {
    for (const auto& building : GameCore::Definitions::GetBuildingDefinitions()) {
        const int index = building->GetCollectionIndex();
        if (index != -1) city->EditGold().ChangeBuildingCostModifier(index, amount);
    }
}

void change_districts(GameEffects::CityReference city, int amount) {
    for (const auto& district : GameCore::Definitions::GetDistrictDefinitions()) {
        const int index = district->GetCollectionIndex();
        if (index != -1) city->EditGold().ChangeDistrictCostModifier(index, amount);
    }
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2345420
bool AdjustBuildingPurchaseCost::Initialize(const EffectParameters& parameters) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eBuildingType = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType", buildings, -1));
    return true;
}

// Linux XP2 RVA 0x23454f0
bool AdjustBuildingPurchaseCost::Apply(CityReference city) {
    Simulation::PurchaseEffects::change_building(city, m_eBuildingType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2345550
bool AdjustBuildingPurchaseCost::Remove(CityReference city) {
    Simulation::PurchaseEffects::change_building(city, m_eBuildingType, Simulation::PurchaseEffects::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x24c6a70
AdjustUnitPurchaseCost::AdjustUnitPurchaseCost() = default;

// Linux XP2 RVA 0x235ab00
bool AdjustUnitPurchaseCost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    ArgumentProcessor::ArgumentIndexList units;
    const auto end = args.GetDefinitionIndices("UnitType", GameCore::Definitions::GetUnitDefinitions(), units);
    m_Units.clear();
    m_Units.reserve(units.size());
    for (auto it = units.begin(); it != end; ++it)
        m_Units.push_back(GameCore::UnitTypes(*it));

    std::array<int, 32> amounts;
    const auto last = args.GetNumericValues("Amount", amounts);
    m_Amounts.clear();
    m_Amounts.reserve(amounts.size());
    for (auto it = amounts.begin(); it != last; ++it)
        m_Amounts.push_back(GameCore::FixedPoint::AsInt(*it));
    return true;
}

// Linux XP2 RVA 0x235ac60
bool AdjustUnitPurchaseCost::Apply(CityReference city) {
    return Simulation::PurchaseEffects::change_units(city, m_Units, m_Amounts, false);
}

// Linux XP2 RVA 0x235ad50
bool AdjustUnitPurchaseCost::Remove(CityReference city) {
    return Simulation::PurchaseEffects::change_units(city, m_Units, m_Amounts, true);
}

// Linux XP2 RVA 0x23cd4b0
bool AdjustAllUnitsPurchaseCost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_UnitDomain = args.GetStringValue("UnitDomain", "");
    m_bCivilian = args.GetBooleanValue("IncludeCivilian", false);
    return true;
}

// Linux XP2 RVA 0x23cd620
bool AdjustAllUnitsPurchaseCost::Apply(CityReference city) {
    Simulation::PurchaseEffects::change_domain(city, m_UnitDomain, m_bCivilian, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23cd7e0
bool AdjustAllUnitsPurchaseCost::Remove(CityReference city) {
    Simulation::PurchaseEffects::change_domain(city, m_UnitDomain, m_bCivilian, Simulation::PurchaseEffects::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23a17e0
bool AdjustAllBuildingsPurchaseCost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a1860
bool AdjustAllBuildingsPurchaseCost::Apply(CityReference city) {
    Simulation::PurchaseEffects::change_buildings(city, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a18e0
bool AdjustAllBuildingsPurchaseCost::Remove(CityReference city) {
    Simulation::PurchaseEffects::change_buildings(city, Simulation::PurchaseEffects::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23cd150
bool AdjustAllDistrictsPurchaseCost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cd1d0
bool AdjustAllDistrictsPurchaseCost::Apply(CityReference city) {
    Simulation::PurchaseEffects::change_districts(city, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23cd250
bool AdjustAllDistrictsPurchaseCost::Remove(CityReference city) {
    Simulation::PurchaseEffects::change_districts(city, Simulation::PurchaseEffects::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23a2d70
bool AdjustCityGoldFromCitizens::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a2df0
bool AdjustCityGoldFromCitizens::Apply(CityReference city) {
    city->EditGold().ChangeGoldFromCitizens(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2e10
bool AdjustCityGoldFromCitizens::Remove(CityReference city) {
    city->EditGold().ChangeGoldFromCitizens(Simulation::PurchaseEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2352e10
bool AdjustPlotPurchaseCost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2352e90
bool AdjustPlotPurchaseCost::Apply(CityReference city) {
    city->EditGold().ChangePlotCostModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2352eb0
bool AdjustPlotPurchaseCost::Remove(CityReference city) {
    city->EditGold().ChangePlotCostModifier(Simulation::PurchaseEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d5ff0
bool AdjustPlotPurchaseCostTerrain::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_TerrainType = GameCore::TerrainTypes(args.GetDefinitionIndex(
        "TerrainType", GameCore::Definitions::GetTerrainDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d60b0
bool AdjustPlotPurchaseCostTerrain::Apply(CityReference city) {
    city->EditGold().ChangePlotCostTerrainModifier(m_TerrainType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d60d0
bool AdjustPlotPurchaseCostTerrain::Remove(CityReference city) {
    city->EditGold().ChangePlotCostTerrainModifier(m_TerrainType, Simulation::PurchaseEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2369510
bool EnableBuildingFaithPurchase::Initialize(const EffectParameters& parameters) {
    const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
    ArgumentProcessor args(parameters);
    m_eDistrict = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType", districts, -1));
    return true;
}

// Linux XP2 RVA 0x2369590
bool EnableBuildingFaithPurchase::Apply(CityReference city) {
    city->EditGold().SetBuildingFaithPurchaseByDistrict(m_eDistrict, true);
    return true;
}

// Linux XP2 RVA 0x23695b0
bool EnableBuildingFaithPurchase::Remove(CityReference city) {
    city->EditGold().SetBuildingFaithPurchaseByDistrict(m_eDistrict, false);
    return true;
}

// Linux XP2 RVA 0x23695f0
bool EnableSpecificBuildingFaithPurchase::Initialize(Simulation::PurchaseEffects::Int type) {
    building = type;
    return true;
}

// Linux XP2 RVA 0x2369670
bool EnableSpecificBuildingFaithPurchase::Apply(GameCore::City::Gold& gold) const {
    gold.SetBuildingFaithPurchaseEnabled(building, true);
    return true;
}

// Linux XP2 RVA 0x2369690
bool EnableSpecificBuildingFaithPurchase::Remove(GameCore::City::Gold& gold) const {
    gold.SetBuildingFaithPurchaseEnabled(building, false);
    return true;
}

// Linux XP2 RVA 0x23696d0
bool EnableUnitFaithPurchase::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_szTag = args.GetStringValue("Tag", nullptr);
    return true;
}

// Linux XP2 RVA 0x23697c0
bool EnableUnitFaithPurchase::Apply(CityReference city) {
    city->EditGold().SetUnitFaithPurchaseByTag(m_szTag, true);
    return true;
}

// Linux XP2 RVA 0x23697f0
bool EnableUnitFaithPurchase::Remove(CityReference city) {
    city->EditGold().SetUnitFaithPurchaseByTag(m_szTag, false);
    return true;
}

// Linux XP2 RVA 0x23a17c0
const char* AdjustAllBuildingsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_BUILDINGS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23a17d0
void AdjustAllBuildingsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cd130
const char* AdjustAllDistrictsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23cd140
void AdjustAllDistrictsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cd490
const char* AdjustAllUnitsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_UNITS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23cd4a0
void AdjustAllUnitsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2345400
const char* AdjustBuildingPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_BUILDING_PURCHASE_COST"; }

// Linux XP2 RVA 0x2345410
void AdjustBuildingPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a2d50
const char* AdjustCityGoldFromCitizens::GetTypeName() { return "EFFECT_ADJUST_CITY_GOLD_FROM_CITIZENS"; }

// Linux XP2 RVA 0x23a2d60
void AdjustCityGoldFromCitizens::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2352df0
const char* AdjustPlotPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_PLOT_PURCHASE_COST"; }

// Linux XP2 RVA 0x2352e00
void AdjustPlotPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d5fd0
const char* AdjustPlotPurchaseCostTerrain::GetTypeName() { return "EFFECT_ADJUST_PLOT_PURCHASE_COST_TERRAIN"; }

// Linux XP2 RVA 0x23d5fe0
void AdjustPlotPurchaseCostTerrain::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235aae0
const char* AdjustUnitPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_UNIT_PURCHASE_COST"; }

// Linux XP2 RVA 0x235aaf0
void AdjustUnitPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23694f0
const char* EnableBuildingFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_BUILDING_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x2369500
void EnableBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23695d0
const char* EnableSpecificBuildingFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_SPECIFIC_BUILDING_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x23695e0
void EnableSpecificBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e0990
void EnableSpecificBuildingFaithPurchase::Construct() {
    /* XP2 assembly
    0x24e0990: push   rbx
    0x24e0991: mov    rbx,rdi
    0x24e0994: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e0999: mov    rax,QWORD PTR [rip+0x1635f88]        # 3b16928 <vtable for GameEffects::Effects::EnableSpecificBuildingFaithPurchase+0xcf0a0>
    0x24e09a0: add    rax,0x10
    0x24e09a4: mov    QWORD PTR [rbx],rax
    0x24e09a7: pop    rbx
    0x24e09a8: ret
    */
    ::xp2::unimplemented(0x24e0990);
}

// Linux XP2 RVA 0x23696b0
const char* EnableUnitFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_UNIT_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x23696c0
void EnableUnitFaithPurchase::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
