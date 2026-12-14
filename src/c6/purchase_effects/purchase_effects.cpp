#include "c6/purchase_effects/purchase_effects.hpp"
#include "c6/found_city/found_city.hpp"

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
