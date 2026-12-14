#include "GameEffects/Effects/Purchase.hpp"
#include "GameEffects/Effects/CityOwner.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/City/Founding.hpp"

#include <algorithm>

namespace Simulation::PurchaseEffects {
namespace {

Int negate(Int amount) { return static_cast<Int>(0u - static_cast<std::uint32_t>(amount)); }

void change_building(GameCore::City::Gold& gold, const PlayerBuildingProduction& player, Int type, Int amount) {
    if (gold.GetCity().GetOwner() == -1) return;
    const auto index = player.GetBuildBuilding(type);
    if (index != -1) gold.ChangeBuildingCostModifier(index, amount);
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

void change_domain(GameCore::City::Gold& gold, std::span<const TrainingDefinition> definitions,
    const GameEffects::Effects::AdjustAllUnitsPurchaseCost& effect, Int amount) {
    for (Int i = 0; i < std::ssize(definitions); ++i) {
        const auto& unit = definitions[i];
        if (!unit.domain_name) continue;
        if (*unit.domain_name != effect.domain && !effect.domain.empty() && effect.domain != "DOMAIN_ALL")
            continue;
        if (unit.formation_class == 2 && !effect.include_civilian) continue;
        gold.ChangeUnitCostModifier(i, amount);
    }
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2345420
bool AdjustBuildingPurchaseCost::Initialize(Simulation::PurchaseEffects::Int type, Simulation::PurchaseEffects::Int amount_q8) {
    amount = amount_q8 >> 8;
    building = type;
    return true;
}

// Linux XP2 RVA 0x23454f0
bool AdjustBuildingPurchaseCost::Apply(GameCore::City::Gold& gold, const Simulation::PlayerBuildingProduction& player) const {
    Simulation::PurchaseEffects::change_building(gold, player, building, amount);
    return true;
}

// Linux XP2 RVA 0x2345550
bool AdjustBuildingPurchaseCost::Remove(GameCore::City::Gold& gold, const Simulation::PlayerBuildingProduction& player) const {
    Simulation::PurchaseEffects::change_building(gold, player, building, Simulation::PurchaseEffects::negate(amount));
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
bool AdjustAllUnitsPurchaseCost::Initialize(Simulation::PurchaseEffects::Int amount_q8, std::string unit_domain, bool civilians) {
    amount = amount_q8 >> 8;
    domain = std::move(unit_domain);
    include_civilian = civilians;
    return true;
}

// Linux XP2 RVA 0x23cd620
bool AdjustAllUnitsPurchaseCost::Apply(GameCore::City::Gold& gold, std::span<const Simulation::TrainingDefinition> definitions) const {
    Simulation::PurchaseEffects::change_domain(gold, definitions, *this, amount);
    return true;
}

// Linux XP2 RVA 0x23cd7e0
bool AdjustAllUnitsPurchaseCost::Remove(GameCore::City::Gold& gold, std::span<const Simulation::TrainingDefinition> definitions) const {
    Simulation::PurchaseEffects::change_domain(gold, definitions, *this, Simulation::PurchaseEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a17e0
bool AdjustAllBuildingsPurchaseCost::Initialize(Simulation::PurchaseEffects::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1860
bool AdjustAllBuildingsPurchaseCost::Apply(GameCore::City::Gold& gold) const {
    for (Simulation::PurchaseEffects::Int i = 0; i < std::ssize(gold.building_discount); ++i)
        gold.ChangeBuildingCostModifier(i, amount);
    return true;
}

// Linux XP2 RVA 0x23a18e0
bool AdjustAllBuildingsPurchaseCost::Remove(GameCore::City::Gold& gold) const {
    for (Simulation::PurchaseEffects::Int i = 0; i < std::ssize(gold.building_discount); ++i)
        gold.ChangeBuildingCostModifier(i, Simulation::PurchaseEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cd150
bool AdjustAllDistrictsPurchaseCost::Initialize(Simulation::PurchaseEffects::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd1d0
bool AdjustAllDistrictsPurchaseCost::Apply(GameCore::City::Gold& gold) const {
    for (Simulation::PurchaseEffects::Int i = 0; i < std::ssize(gold.district_discount); ++i)
        gold.ChangeDistrictCostModifier(i, amount);
    return true;
}

// Linux XP2 RVA 0x23cd250
bool AdjustAllDistrictsPurchaseCost::Remove(GameCore::City::Gold& gold) const {
    for (Simulation::PurchaseEffects::Int i = 0; i < std::ssize(gold.district_discount); ++i)
        gold.ChangeDistrictCostModifier(i, Simulation::PurchaseEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a2d70
bool AdjustCityGoldFromCitizens::Initialize(Simulation::PurchaseEffects::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2df0
bool AdjustCityGoldFromCitizens::Apply(GameCore::City::Gold& gold) const {
    gold.ChangeGoldFromCitizens(amount);
    return true;
}

// Linux XP2 RVA 0x23a2e10
bool AdjustCityGoldFromCitizens::Remove(GameCore::City::Gold& gold) const {
    gold.ChangeGoldFromCitizens(Simulation::PurchaseEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2352e10
bool AdjustPlotPurchaseCost::Initialize(Simulation::PurchaseEffects::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2352e90
bool AdjustPlotPurchaseCost::Apply(Simulation::CityPurchase& city) const {
    city.ChangePlotCostModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2352eb0
bool AdjustPlotPurchaseCost::Remove(Simulation::CityPurchase& city) const {
    city.ChangePlotCostModifier(Simulation::PurchaseEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d5ff0
bool AdjustPlotPurchaseCostTerrain::Initialize(Simulation::PurchaseEffects::Int type, Simulation::PurchaseEffects::Int amount_q8) {
    amount = amount_q8 >> 8;
    terrain = type;
    return true;
}

// Linux XP2 RVA 0x23d60b0
bool AdjustPlotPurchaseCostTerrain::Apply(Simulation::CityPurchase& city) const {
    city.ChangePlotCostTerrainModifier(terrain, amount);
    return true;
}

// Linux XP2 RVA 0x23d60d0
bool AdjustPlotPurchaseCostTerrain::Remove(Simulation::CityPurchase& city) const {
    city.ChangePlotCostTerrainModifier(terrain, Simulation::PurchaseEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2369510
bool EnableBuildingFaithPurchase::Initialize(Simulation::PurchaseEffects::Int type) {
    district = type;
    return true;
}

// Linux XP2 RVA 0x2369590
bool EnableBuildingFaithPurchase::Apply(GameCore::City::Gold& gold, std::span<const Simulation::BuildingDefinition> definitions) const {
    gold.SetBuildingFaithPurchaseByDistrict(district, true, definitions);
    return true;
}

// Linux XP2 RVA 0x23695b0
bool EnableBuildingFaithPurchase::Remove(GameCore::City::Gold& gold, std::span<const Simulation::BuildingDefinition> definitions) const {
    gold.SetBuildingFaithPurchaseByDistrict(district, false, definitions);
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
bool EnableUnitFaithPurchase::Initialize(std::string unit_tag) {
    tag = std::move(unit_tag);
    return true;
}

// Linux XP2 RVA 0x23697c0
bool EnableUnitFaithPurchase::Apply(GameCore::City::Gold& gold, std::span<const Simulation::TrainingDefinition> definitions,
        const GameCore::Tag::Repository& tags, bool heroes_active) const {
    gold.SetUnitFaithPurchaseByTag(tag, true, definitions, tags, heroes_active);
    return true;
}

// Linux XP2 RVA 0x23697f0
bool EnableUnitFaithPurchase::Remove(GameCore::City::Gold& gold, std::span<const Simulation::TrainingDefinition> definitions,
        const GameCore::Tag::Repository& tags, bool heroes_active) const {
    gold.SetUnitFaithPurchaseByTag(tag, false, definitions, tags, heroes_active);
    return true;
}

// Linux XP2 RVA 0x23a17c0
const char* AdjustAllBuildingsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_BUILDINGS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23a17d0
void AdjustAllBuildingsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2574170
void AdjustAllBuildingsPurchaseCost::Construct() {
    /* XP2 assembly
    0x2574170: push   rbx
    0x2574171: mov    rbx,rdi
    0x2574174: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2574179: mov    rax,QWORD PTR [rip+0x1592ad0]        # 3b06c50 <vtable for GameEffects::Effects::AdjustAllBuildingsPurchaseCost+0xb6d38>
    0x2574180: add    rax,0x10
    0x2574184: mov    QWORD PTR [rbx],rax
    0x2574187: pop    rbx
    0x2574188: ret
    */
    ::xp2::unimplemented(0x2574170);
}

// Linux XP2 RVA 0x23cd130
const char* AdjustAllDistrictsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23cd140
void AdjustAllDistrictsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e3e80
void AdjustAllDistrictsPurchaseCost::Construct() {
    /* XP2 assembly
    0x25e3e80: push   rbx
    0x25e3e81: mov    rbx,rdi
    0x25e3e84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e3e89: mov    rax,QWORD PTR [rip+0x153d0a0]        # 3b20f30 <vtable for GameEffects::Effects::AdjustAllDistrictsPurchaseCost+0xc9078>
    0x25e3e90: add    rax,0x10
    0x25e3e94: mov    QWORD PTR [rbx],rax
    0x25e3e97: pop    rbx
    0x25e3e98: ret
    */
    ::xp2::unimplemented(0x25e3e80);
}

// Linux XP2 RVA 0x23cd490
const char* AdjustAllUnitsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_UNITS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23cd4a0
void AdjustAllUnitsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e4ec0
void AdjustAllUnitsPurchaseCost::Construct() {
    /* XP2 assembly
    0x25e4ec0: push   rbx
    0x25e4ec1: mov    rbx,rdi
    0x25e4ec4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e4ec9: mov    rax,QWORD PTR [rip+0x1527908]        # 3b0c7d8 <vtable for GameEffects::Effects::AdjustAllUnitsPurchaseCost+0xb4740>
    0x25e4ed0: add    rax,0x10
    0x25e4ed4: mov    QWORD PTR [rbx],rax
    0x25e4ed7: xorps  xmm0,xmm0
    0x25e4eda: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25e4ede: mov    QWORD PTR [rbx+0x20],0x0
    0x25e4ee6: pop    rbx
    0x25e4ee7: ret
    */
    ::xp2::unimplemented(0x25e4ec0);
}

// Linux XP2 RVA 0x2345400
const char* AdjustBuildingPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_BUILDING_PURCHASE_COST"; }

// Linux XP2 RVA 0x2345410
void AdjustBuildingPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246ec20
void AdjustBuildingPurchaseCost::Construct() {
    /* XP2 assembly
    0x246ec20: push   rbx
    0x246ec21: mov    rbx,rdi
    0x246ec24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246ec29: mov    rax,QWORD PTR [rip+0x169ff60]        # 3b0eb90 <vtable for GameEffects::Effects::AdjustBuildingPurchaseCost+0xd4738>
    0x246ec30: add    rax,0x10
    0x246ec34: mov    QWORD PTR [rbx],rax
    0x246ec37: pop    rbx
    0x246ec38: ret
    */
    ::xp2::unimplemented(0x246ec20);
}

// Linux XP2 RVA 0x23a2d50
const char* AdjustCityGoldFromCitizens::GetTypeName() { return "EFFECT_ADJUST_CITY_GOLD_FROM_CITIZENS"; }

// Linux XP2 RVA 0x23a2d60
void AdjustCityGoldFromCitizens::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2579790
void AdjustCityGoldFromCitizens::Construct() {
    /* XP2 assembly
    0x2579790: push   rbx
    0x2579791: mov    rbx,rdi
    0x2579794: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2579799: mov    rax,QWORD PTR [rip+0x15a0478]        # 3b19c18 <vtable for GameEffects::Effects::AdjustCityGoldFromCitizens+0xc9320>
    0x25797a0: add    rax,0x10
    0x25797a4: mov    QWORD PTR [rbx],rax
    0x25797a7: pop    rbx
    0x25797a8: ret
    */
    ::xp2::unimplemented(0x2579790);
}

// Linux XP2 RVA 0x2352df0
const char* AdjustPlotPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_PLOT_PURCHASE_COST"; }

// Linux XP2 RVA 0x2352e00
void AdjustPlotPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a6b90
void AdjustPlotPurchaseCost::Construct() {
    /* XP2 assembly
    0x24a6b90: push   rbx
    0x24a6b91: mov    rbx,rdi
    0x24a6b94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24a6b99: mov    rax,QWORD PTR [rip+0x1673bc0]        # 3b1a760 <vtable for GameEffects::Effects::AdjustPlotPurchaseCost+0xd9c78>
    0x24a6ba0: add    rax,0x10
    0x24a6ba4: mov    QWORD PTR [rbx],rax
    0x24a6ba7: pop    rbx
    0x24a6ba8: ret
    */
    ::xp2::unimplemented(0x24a6b90);
}

// Linux XP2 RVA 0x23d5fd0
const char* AdjustPlotPurchaseCostTerrain::GetTypeName() { return "EFFECT_ADJUST_PLOT_PURCHASE_COST_TERRAIN"; }

// Linux XP2 RVA 0x23d5fe0
void AdjustPlotPurchaseCostTerrain::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2608ca0
void AdjustPlotPurchaseCostTerrain::Construct() {
    /* XP2 assembly
    0x2608ca0: push   rbx
    0x2608ca1: mov    rbx,rdi
    0x2608ca4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2608ca9: mov    rax,QWORD PTR [rip+0x1507f28]        # 3b10bd8 <vtable for GameEffects::Effects::AdjustPlotPurchaseCostTerrain+0xb4910>
    0x2608cb0: add    rax,0x10
    0x2608cb4: mov    QWORD PTR [rbx],rax
    0x2608cb7: pop    rbx
    0x2608cb8: ret
    */
    ::xp2::unimplemented(0x2608ca0);
}

// Linux XP2 RVA 0x235aae0
const char* AdjustUnitPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_UNIT_PURCHASE_COST"; }

// Linux XP2 RVA 0x235aaf0
void AdjustUnitPurchaseCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23694f0
const char* EnableBuildingFaithPurchase::GetTypeName() { return "EFFECT_ENABLE_BUILDING_FAITH_PURCHASE"; }

// Linux XP2 RVA 0x2369500
void EnableBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e0430
void EnableBuildingFaithPurchase::Construct() {
    /* XP2 assembly
    0x24e0430: push   rbx
    0x24e0431: mov    rbx,rdi
    0x24e0434: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e0439: mov    rax,QWORD PTR [rip+0x1630588]        # 3b109c8 <vtable for GameEffects::Effects::EnableBuildingFaithPurchase+0xc91e8>
    0x24e0440: add    rax,0x10
    0x24e0444: mov    QWORD PTR [rbx],rax
    0x24e0447: pop    rbx
    0x24e0448: ret
    */
    ::xp2::unimplemented(0x24e0430);
}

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

// XP2 pending 0x24e0ef0
void EnableUnitFaithPurchase::Construct() {
    /* XP2 assembly
    0x24e0ef0: push   rbx
    0x24e0ef1: mov    rbx,rdi
    0x24e0ef4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e0ef9: mov    rax,QWORD PTR [rip+0x16263d0]        # 3b072d0 <vtable for GameEffects::Effects::EnableUnitFaithPurchase+0xbf9a8>
    0x24e0f00: add    rax,0x10
    0x24e0f04: mov    QWORD PTR [rbx],rax
    0x24e0f07: xorps  xmm0,xmm0
    0x24e0f0a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24e0f0e: mov    QWORD PTR [rbx+0x18],0x0
    0x24e0f16: pop    rbx
    0x24e0f17: ret
    */
    ::xp2::unimplemented(0x24e0ef0);
}

} // namespace GameEffects::Effects
