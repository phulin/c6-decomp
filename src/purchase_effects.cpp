#include "c6/purchase_effects.hpp"
#include "c6/found_city.hpp"

#include <algorithm>

namespace c6::purchase_effects {
namespace {

Int negate(Int amount) { return static_cast<Int>(0u - static_cast<std::uint32_t>(amount)); }

void change_building(CityGold& gold, const PlayerBuildingProduction& player, Int type, Int amount) {
    if (gold.GetCity().GetOwner() == -1) return;
    const auto index = player.GetBuildBuilding(type);
    if (index != -1) gold.ChangeBuildingCostModifier(index, amount);
}

bool change_units(CityGold& gold, const initialization::GrantPlayer& owner,
    const AdjustUnitPurchaseCost& effect, bool remove) {
    if (effect.amounts.empty()) return false;
    for (std::size_t i = 0; i < effect.units.size(); ++i) {
        const auto index = owner.GetBuildUnit(effect.units[i]);
        if (index == -1) continue;
        const auto amount = effect.amounts[i < effect.amounts.size() ? i : 0];
        gold.ChangeUnitCostModifier(index, remove ? negate(amount) : amount);
    }
    return true;
}

void change_domain(CityGold& gold, std::span<const TrainingDefinition> definitions,
    const AdjustAllUnitsPurchaseCost& effect, Int amount) {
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

// Linux XP2 RVA 0x2345420
bool AdjustBuildingPurchaseCost::Initialize(Int type, Int amount_q8) {
    amount = amount_q8 >> 8;
    building = type;
    return true;
}

// Linux XP2 RVA 0x23454f0
bool AdjustBuildingPurchaseCost::Apply(CityGold& gold, const PlayerBuildingProduction& player) const {
    change_building(gold, player, building, amount);
    return true;
}

// Linux XP2 RVA 0x2345550
bool AdjustBuildingPurchaseCost::Remove(CityGold& gold, const PlayerBuildingProduction& player) const {
    change_building(gold, player, building, negate(amount));
    return true;
}

// Linux XP2 RVA 0x235ab00
bool AdjustUnitPurchaseCost::Initialize(std::span<const Int> types, std::span<const Int> amounts_q8) {
    types = types.first(std::min<std::size_t>(32, types.size()));
    units.assign(types.begin(), types.end());
    amounts.clear();
    for (auto value : amounts_q8.first(std::min<std::size_t>(32, amounts_q8.size())))
        amounts.push_back(value >> 8);
    return true;
}

// Linux XP2 RVA 0x235ac60
bool AdjustUnitPurchaseCost::Apply(CityGold& gold, const initialization::GrantPlayer& owner) const {
    return change_units(gold, owner, *this, false);
}

// Linux XP2 RVA 0x235ad50
bool AdjustUnitPurchaseCost::Remove(CityGold& gold, const initialization::GrantPlayer& owner) const {
    return change_units(gold, owner, *this, true);
}

// Linux XP2 RVA 0x23cd4b0
bool AdjustAllUnitsPurchaseCost::Initialize(Int amount_q8, std::string unit_domain, bool civilians) {
    amount = amount_q8 >> 8;
    domain = std::move(unit_domain);
    include_civilian = civilians;
    return true;
}

// Linux XP2 RVA 0x23cd620
bool AdjustAllUnitsPurchaseCost::Apply(CityGold& gold, std::span<const TrainingDefinition> definitions) const {
    change_domain(gold, definitions, *this, amount);
    return true;
}

// Linux XP2 RVA 0x23cd7e0
bool AdjustAllUnitsPurchaseCost::Remove(CityGold& gold, std::span<const TrainingDefinition> definitions) const {
    change_domain(gold, definitions, *this, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a17e0
bool AdjustAllBuildingsPurchaseCost::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1860
bool AdjustAllBuildingsPurchaseCost::Apply(CityGold& gold) const {
    for (Int i = 0; i < std::ssize(gold.building_discount); ++i)
        gold.ChangeBuildingCostModifier(i, amount);
    return true;
}

// Linux XP2 RVA 0x23a18e0
bool AdjustAllBuildingsPurchaseCost::Remove(CityGold& gold) const {
    for (Int i = 0; i < std::ssize(gold.building_discount); ++i)
        gold.ChangeBuildingCostModifier(i, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cd150
bool AdjustAllDistrictsPurchaseCost::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd1d0
bool AdjustAllDistrictsPurchaseCost::Apply(CityGold& gold) const {
    for (Int i = 0; i < std::ssize(gold.district_discount); ++i)
        gold.ChangeDistrictCostModifier(i, amount);
    return true;
}

// Linux XP2 RVA 0x23cd250
bool AdjustAllDistrictsPurchaseCost::Remove(CityGold& gold) const {
    for (Int i = 0; i < std::ssize(gold.district_discount); ++i)
        gold.ChangeDistrictCostModifier(i, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a2d70
bool AdjustCityGoldFromCitizens::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2df0
bool AdjustCityGoldFromCitizens::Apply(CityGold& gold) const {
    gold.ChangeGoldFromCitizens(amount);
    return true;
}

// Linux XP2 RVA 0x23a2e10
bool AdjustCityGoldFromCitizens::Remove(CityGold& gold) const {
    gold.ChangeGoldFromCitizens(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2352e10
bool AdjustPlotPurchaseCost::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2352e90
bool AdjustPlotPurchaseCost::Apply(CityPurchase& city) const {
    city.ChangePlotCostModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2352eb0
bool AdjustPlotPurchaseCost::Remove(CityPurchase& city) const {
    city.ChangePlotCostModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d5ff0
bool AdjustPlotPurchaseCostTerrain::Initialize(Int type, Int amount_q8) {
    amount = amount_q8 >> 8;
    terrain = type;
    return true;
}

// Linux XP2 RVA 0x23d60b0
bool AdjustPlotPurchaseCostTerrain::Apply(CityPurchase& city) const {
    city.ChangePlotCostTerrainModifier(terrain, amount);
    return true;
}

// Linux XP2 RVA 0x23d60d0
bool AdjustPlotPurchaseCostTerrain::Remove(CityPurchase& city) const {
    city.ChangePlotCostTerrainModifier(terrain, negate(amount));
    return true;
}

// Linux XP2 RVA 0x2369510
bool EnableBuildingFaithPurchase::Initialize(Int type) {
    district = type;
    return true;
}

// Linux XP2 RVA 0x2369590
bool EnableBuildingFaithPurchase::Apply(CityGold& gold, std::span<const BuildingDefinition> definitions) const {
    gold.SetBuildingFaithPurchaseByDistrict(district, true, definitions);
    return true;
}

// Linux XP2 RVA 0x23695b0
bool EnableBuildingFaithPurchase::Remove(CityGold& gold, std::span<const BuildingDefinition> definitions) const {
    gold.SetBuildingFaithPurchaseByDistrict(district, false, definitions);
    return true;
}

// Linux XP2 RVA 0x23695f0
bool EnableSpecificBuildingFaithPurchase::Initialize(Int type) {
    building = type;
    return true;
}

// Linux XP2 RVA 0x2369670
bool EnableSpecificBuildingFaithPurchase::Apply(CityGold& gold) const {
    gold.SetBuildingFaithPurchaseEnabled(building, true);
    return true;
}

// Linux XP2 RVA 0x2369690
bool EnableSpecificBuildingFaithPurchase::Remove(CityGold& gold) const {
    gold.SetBuildingFaithPurchaseEnabled(building, false);
    return true;
}

// Linux XP2 RVA 0x23696d0
bool EnableUnitFaithPurchase::Initialize(std::string unit_tag) {
    tag = std::move(unit_tag);
    return true;
}

// Linux XP2 RVA 0x23697c0
bool EnableUnitFaithPurchase::Apply(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const {
    gold.SetUnitFaithPurchaseByTag(tag, true, definitions, tags, heroes_active);
    return true;
}

// Linux XP2 RVA 0x23697f0
bool EnableUnitFaithPurchase::Remove(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const {
    gold.SetUnitFaithPurchaseByTag(tag, false, definitions, tags, heroes_active);
    return true;
}

} // namespace c6::purchase_effects

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllBuildingsPurchaseCost
// XP2 pending 0x2435830
c6::purchase_effects::AdjustAllBuildingsPurchaseCost::~AdjustAllBuildingsPurchaseCost() {
    throw "TODO: reconstruct 0x2435830";
}
// XP2 pending 0x2574170
c6::purchase_effects::AdjustAllBuildingsPurchaseCost::AdjustAllBuildingsPurchaseCost() {
    throw "TODO: reconstruct 0x2574170";
}
// XP2 pending 0x23a17c0
const char * c6::purchase_effects::AdjustAllBuildingsPurchaseCost::GetTypeName() {
    throw "TODO: reconstruct 0x23a17c0";
}
// XP2 pending 0x23a17d0
void c6::purchase_effects::AdjustAllBuildingsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a17d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllDistrictsPurchaseCost
// XP2 pending 0x2437380
c6::purchase_effects::AdjustAllDistrictsPurchaseCost::~AdjustAllDistrictsPurchaseCost() {
    throw "TODO: reconstruct 0x2437380";
}
// XP2 pending 0x25e3e80
c6::purchase_effects::AdjustAllDistrictsPurchaseCost::AdjustAllDistrictsPurchaseCost() {
    throw "TODO: reconstruct 0x25e3e80";
}
// XP2 pending 0x23cd130
const char * c6::purchase_effects::AdjustAllDistrictsPurchaseCost::GetTypeName() {
    throw "TODO: reconstruct 0x23cd130";
}
// XP2 pending 0x23cd140
void c6::purchase_effects::AdjustAllDistrictsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cd140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllUnitsPurchaseCost
// XP2 pending 0x24373e0
c6::purchase_effects::AdjustAllUnitsPurchaseCost::~AdjustAllUnitsPurchaseCost() {
    throw "TODO: reconstruct 0x24373e0";
}
// XP2 pending 0x2437410
c6::purchase_effects::AdjustAllUnitsPurchaseCost::~AdjustAllUnitsPurchaseCost() {
    throw "TODO: reconstruct 0x2437410";
}
// XP2 pending 0x25e4ec0
c6::purchase_effects::AdjustAllUnitsPurchaseCost::AdjustAllUnitsPurchaseCost() {
    throw "TODO: reconstruct 0x25e4ec0";
}
// XP2 pending 0x23cd490
const char * c6::purchase_effects::AdjustAllUnitsPurchaseCost::GetTypeName() {
    throw "TODO: reconstruct 0x23cd490";
}
// XP2 pending 0x23cd4a0
void c6::purchase_effects::AdjustAllUnitsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cd4a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingPurchaseCost
// XP2 pending 0x24310a0
c6::purchase_effects::AdjustBuildingPurchaseCost::~AdjustBuildingPurchaseCost() {
    throw "TODO: reconstruct 0x24310a0";
}
// XP2 pending 0x246ec20
c6::purchase_effects::AdjustBuildingPurchaseCost::AdjustBuildingPurchaseCost() {
    throw "TODO: reconstruct 0x246ec20";
}
// XP2 pending 0x2345400
const char * c6::purchase_effects::AdjustBuildingPurchaseCost::GetTypeName() {
    throw "TODO: reconstruct 0x2345400";
}
// XP2 pending 0x2345410
void c6::purchase_effects::AdjustBuildingPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2345410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGoldFromCitizens
// XP2 pending 0x2435a90
c6::purchase_effects::AdjustCityGoldFromCitizens::~AdjustCityGoldFromCitizens() {
    throw "TODO: reconstruct 0x2435a90";
}
// XP2 pending 0x2579790
c6::purchase_effects::AdjustCityGoldFromCitizens::AdjustCityGoldFromCitizens() {
    throw "TODO: reconstruct 0x2579790";
}
// XP2 pending 0x23a2d50
const char * c6::purchase_effects::AdjustCityGoldFromCitizens::GetTypeName() {
    throw "TODO: reconstruct 0x23a2d50";
}
// XP2 pending 0x23a2d60
void c6::purchase_effects::AdjustCityGoldFromCitizens::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlotPurchaseCost
// XP2 pending 0x2432780
c6::purchase_effects::AdjustPlotPurchaseCost::~AdjustPlotPurchaseCost() {
    throw "TODO: reconstruct 0x2432780";
}
// XP2 pending 0x24a6b90
c6::purchase_effects::AdjustPlotPurchaseCost::AdjustPlotPurchaseCost() {
    throw "TODO: reconstruct 0x24a6b90";
}
// XP2 pending 0x2352df0
const char * c6::purchase_effects::AdjustPlotPurchaseCost::GetTypeName() {
    throw "TODO: reconstruct 0x2352df0";
}
// XP2 pending 0x2352e00
void c6::purchase_effects::AdjustPlotPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2352e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlotPurchaseCostTerrain
// XP2 pending 0x24381a0
c6::purchase_effects::AdjustPlotPurchaseCostTerrain::~AdjustPlotPurchaseCostTerrain() {
    throw "TODO: reconstruct 0x24381a0";
}
// XP2 pending 0x2608ca0
c6::purchase_effects::AdjustPlotPurchaseCostTerrain::AdjustPlotPurchaseCostTerrain() {
    throw "TODO: reconstruct 0x2608ca0";
}
// XP2 pending 0x23d5fd0
const char * c6::purchase_effects::AdjustPlotPurchaseCostTerrain::GetTypeName() {
    throw "TODO: reconstruct 0x23d5fd0";
}
// XP2 pending 0x23d5fe0
void c6::purchase_effects::AdjustPlotPurchaseCostTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d5fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPurchaseCost
// XP2 pending 0x24335b0
c6::purchase_effects::AdjustUnitPurchaseCost::~AdjustUnitPurchaseCost() {
    throw "TODO: reconstruct 0x24335b0";
}
// XP2 pending 0x24335e0
c6::purchase_effects::AdjustUnitPurchaseCost::~AdjustUnitPurchaseCost() {
    throw "TODO: reconstruct 0x24335e0";
}
// XP2 pending 0x24c6a70
c6::purchase_effects::AdjustUnitPurchaseCost::AdjustUnitPurchaseCost() {
    throw "TODO: reconstruct 0x24c6a70";
}
// XP2 pending 0x235aae0
const char * c6::purchase_effects::AdjustUnitPurchaseCost::GetTypeName() {
    throw "TODO: reconstruct 0x235aae0";
}
// XP2 pending 0x235aaf0
void c6::purchase_effects::AdjustUnitPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235aaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableBuildingFaithPurchase
// XP2 pending 0x2434270
c6::purchase_effects::EnableBuildingFaithPurchase::~EnableBuildingFaithPurchase() {
    throw "TODO: reconstruct 0x2434270";
}
// XP2 pending 0x24e0430
c6::purchase_effects::EnableBuildingFaithPurchase::EnableBuildingFaithPurchase() {
    throw "TODO: reconstruct 0x24e0430";
}
// XP2 pending 0x23694f0
const char * c6::purchase_effects::EnableBuildingFaithPurchase::GetTypeName() {
    throw "TODO: reconstruct 0x23694f0";
}
// XP2 pending 0x2369500
void c6::purchase_effects::EnableBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2369500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableSpecificBuildingFaithPurchase
// XP2 pending 0x2434290
c6::purchase_effects::EnableSpecificBuildingFaithPurchase::~EnableSpecificBuildingFaithPurchase() {
    throw "TODO: reconstruct 0x2434290";
}
// XP2 pending 0x24e0990
c6::purchase_effects::EnableSpecificBuildingFaithPurchase::EnableSpecificBuildingFaithPurchase() {
    throw "TODO: reconstruct 0x24e0990";
}
// XP2 pending 0x23695d0
const char * c6::purchase_effects::EnableSpecificBuildingFaithPurchase::GetTypeName() {
    throw "TODO: reconstruct 0x23695d0";
}
// XP2 pending 0x23695e0
void c6::purchase_effects::EnableSpecificBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23695e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableUnitFaithPurchase
// XP2 pending 0x24342b0
c6::purchase_effects::EnableUnitFaithPurchase::~EnableUnitFaithPurchase() {
    throw "TODO: reconstruct 0x24342b0";
}
// XP2 pending 0x24342e0
c6::purchase_effects::EnableUnitFaithPurchase::~EnableUnitFaithPurchase() {
    throw "TODO: reconstruct 0x24342e0";
}
// XP2 pending 0x24e0ef0
c6::purchase_effects::EnableUnitFaithPurchase::EnableUnitFaithPurchase() {
    throw "TODO: reconstruct 0x24e0ef0";
}
// XP2 pending 0x23696b0
const char * c6::purchase_effects::EnableUnitFaithPurchase::GetTypeName() {
    throw "TODO: reconstruct 0x23696b0";
}
// XP2 pending 0x23696c0
void c6::purchase_effects::EnableUnitFaithPurchase::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23696c0";
}
#endif // XP2 scaffold
