#include "c6/tourism/tourism_effects.hpp"

#include "c6/culture_operations/culture_operations.hpp"
#include "c6/relics/relics.hpp"

namespace c6::tourism {
namespace {
Int negate(Int amount) { return Int(0u - Hash(amount)); }
} // namespace

// Linux XP2 RVA 0x23cee40
std::string_view AdjustCityGreenEnergyTourism::GetTypeName() {
    return "EFFECT_ADJUST_CITY_GREEN_ENERGY_TOURISM";
}

// Linux XP2 RVA 0x23cee60
bool AdjustCityGreenEnergyTourism::Initialize(const modifiers::Definition& definition) {
    modifiers::ArgumentProcessor args(definition, context);
    args.functions = functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23ceee0
bool AdjustCityGreenEnergyTourism::Apply(found_city::Record& city) {
    city.EditCulture().ChangeTourismFromGreenEnergyModifier(amount_);
    return true;
}

// Linux XP2 RVA 0x23cef00
bool AdjustCityGreenEnergyTourism::Remove(found_city::Record& city) {
    city.EditCulture().ChangeTourismFromGreenEnergyModifier(negate(amount_));
    return true;
}

std::optional<modifiers::EffectFactory> TourismEffectFactory(
        Hash type, std::string_view name, std::span<const modifiers::ArgumentFunction> functions) {
    if (name != AdjustCityGreenEnergyTourism::GetTypeName()) return {};
    return modifiers::MakeEffectFactory(type, [functions] {
        auto effect = std::make_shared<AdjustCityGreenEnergyTourism>();
        effect->functions = functions;
        return effect;
    });
}

// Linux XP2 RVA 0x234abf0
bool AdjustDistrictTourismAdjacencyYieldModifier::Initialize(
        const modifiers::ArgumentProcessor& args, std::span<const std::string> yields) {
    amount = args.GetNumericValue("Amount", 0) >> 8;
    yield = args.GetYieldIndex("YieldType", yields, -1);
    return true;
}

// Linux XP2 RVA 0x234acb0
bool AdjustDistrictTourismAdjacencyYieldModifier::Apply(District& district) const {
    district.ChangeTourismAdjacencyYieldModifier(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234acd0
bool AdjustDistrictTourismAdjacencyYieldModifier::Remove(District& district) const {
    district.ChangeTourismAdjacencyYieldModifier(yield, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23469a0
bool AdjustCityGreatWorkYield::Initialize(const Arguments& args) {
    change = args.change_q8 >> 8;
    scaling = args.scaling_q8 >> 8;
    object = args.object;
    yield = args.yield;
    if (change != 0) scaling = 0;
    return true;
}

// Linux XP2 RVA 0x2346b50
bool AdjustCityGreatWorkYield::Apply(CityCulture& city) const {
    city.ChangeGreatWorkYieldModifier(object, yield, change, scaling);
    return true;
}

// Linux XP2 RVA 0x2346b80
bool AdjustCityGreatWorkYield::Remove(CityCulture& city) const {
    city.ChangeGreatWorkYieldModifier(object, yield, negate(change), negate(scaling));
    return true;
}

// Linux XP2 RVA 0x2347f30
bool AdjustCityTourismLateEras::Initialize(const Arguments& args) {
    modifier = args.modifier_q8 >> 8;
    era = args.era;
    return true;
}

// Linux XP2 RVA 0x2347ff0
bool AdjustCityTourismLateEras::Apply(CityCulture& city) const {
    city.SetMinEraEnhancedTourismModifier(era, modifier);
    return true;
}

// Linux XP2 RVA 0x2348010
bool AdjustCityTourismLateEras::Remove(CityCulture& city) const {
    city.SetMinEraEnhancedTourismModifier(-1, 0);
    return true;
}

// Linux XP2 RVA 0x23a3c30
bool AdjustCityTourism::Initialize(const Arguments& args) {
    scaling = args.scaling_q8 >> 8;
    wonders = args.boosts_wonders;
    religious = args.religious;
    improvement = args.improvement;
    object = args.object;
    return true;
}

// Linux XP2 RVA 0x23a3dc0
bool AdjustCityTourism::Apply(City& city, Int source) const {
    city.ChangeTourism(improvement, object, wonders, religious, scaling, source);
    return true;
}

// Linux XP2 RVA 0x23a3e00
bool AdjustCityTourism::Remove(City& city, Int source) const {
    city.ChangeTourism(improvement, object, wonders, religious, negate(scaling), source);
    return true;
}

// Linux XP2 RVA 0x23a3e40
bool AdjustCityTourism::Apply(const modifiers::Object& subject, Int source) const {
    const auto* object = dynamic_cast<CityObject*>(subject.get());
    if (!object || !object->city) return false;
    Apply(*object->city, source);
    return true;
}

// Linux XP2 RVA 0x23a3e80
bool AdjustCityTourism::Remove(const modifiers::Object& subject, Int source) const {
    const auto* object = dynamic_cast<CityObject*>(subject.get());
    if (!object || !object->city) return false;
    Remove(*object->city, source);
    return true;
}

modifiers::Effect AdjustCityTourism::Bind() const {
    modifiers::Effect result;
    result.apply = [rule = *this](const auto& object, Int source) { return rule.Apply(object, source); };
    result.remove = [rule = *this](const auto& object, Int source) { return rule.Remove(object, source); };
    return result;
}

// Linux XP2 RVA 0x234b6e0
bool AdjustExtraGreatWorkSlots::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    slot = args.slot;
    building = args.building;
    return true;
}

// Linux XP2 RVA 0x234b820
bool AdjustExtraGreatWorkSlots::Apply(relics::Buildings& buildings, const PlayerBuildingProduction& player,
                                      const relics::Rules& rules) const {
    buildings.ChangeExtraGreatWorkSlots(player.GetBuildBuilding(building), slot, amount, rules);
    return true;
}

// Linux XP2 RVA 0x234b870
bool AdjustExtraGreatWorkSlots::Remove(relics::Buildings&) const { return false; }

// Linux XP2 RVA 0x234b880
bool AdjustExtraGreatWorkSlots::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236f300
bool GrantYieldPerGreatWorkInCity::Initialize(const Arguments& args) {
    object = args.object;
    yield = args.yield;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236f430
bool GrantYieldPerGreatWorkInCity::Apply(const City& city, const plot_yield::YieldTypes& indices) const {
    const auto count = city.buildings && city.rules.great_works
        ? city.buildings->GetNumGreatWorks(*city.rules.great_works, object) : 0;
    const Int total_q8 = Int((Hash(amount) * Hash(count)) << 8);
    city.rules.world.grants.GrantYield(city.record.GetOwner(), yield, total_q8, indices);
    return false;
}

// Linux XP2 RVA 0x236f4a0
bool GrantYieldPerGreatWorkInCity::Remove(const City&) const { return false; }

// Linux XP2 RVA 0x236f4b0
bool GrantYieldPerGreatWorkInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234e190
bool AdjustPlayerAutoThemedBuilding::Initialize(const Arguments& args) {
    building = args.building;
    return true;
}

// Linux XP2 RVA 0x234e210
bool AdjustPlayerAutoThemedBuilding::Apply(PlayerCulture& player, const PlayerBuildingProduction& production) {
    building = production.GetBuildBuilding(building);
    if (building != -1) player.SetAutoThemedBuilding(building);
    return true;
}

// Linux XP2 RVA 0x234e260
bool AdjustPlayerAutoThemedBuilding::Remove(PlayerCulture& player) const {
    player.SetAutoThemedBuilding(-1);
    return true;
}

// Linux XP2 RVA 0x23cdd00
bool AdjustAutoThemedBuildingsWithXSlots::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    wonder = args.is_wonder;
    return true;
}

// Linux XP2 RVA 0x23cddb0
bool AdjustAutoThemedBuildingsWithXSlots::Apply(PlayerCulture& player) const {
    if (wonder) player.ChangeAutoThemedWondersWithXSlots(amount);
    else player.ChangeAutoThemedBuildingsWithXSlots(amount);
    return true;
}

// Linux XP2 RVA 0x23cddf0
bool AdjustAutoThemedBuildingsWithXSlots::Remove(PlayerCulture& player) const {
    if (wonder) player.ChangeAutoThemedWondersWithXSlots(negate(amount));
    else player.ChangeAutoThemedBuildingsWithXSlots(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d12c0
bool AdjustGreatWorkObjectNoTourism::Initialize(const Arguments& args) {
    object = args.object;
    disabled = args.no_tourism;
    return true;
}

// Linux XP2 RVA 0x23d1360
bool AdjustGreatWorkObjectNoTourism::Apply(PlayerCulture& player) const {
    player.SetGreatWorkObjectNoTourism(object, disabled);
    return true;
}

// Linux XP2 RVA 0x23d1380
bool AdjustGreatWorkObjectNoTourism::Remove(PlayerCulture& player) const {
    player.SetGreatWorkObjectNoTourism(object, !disabled);
    return true;
}

// Linux XP2 RVA 0x23d13d0
bool AdjustGreatWorkObjectTourismModifier::Initialize(const Arguments& args) {
    object = args.object;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d1490
bool AdjustGreatWorkObjectTourismModifier::Apply(PlayerCulture& player) const {
    player.ChangeGreatWorkObjectTourismModifier(object, amount);
    return true;
}

// Linux XP2 RVA 0x23d14b0
bool AdjustGreatWorkObjectTourismModifier::Remove(PlayerCulture& player) const {
    player.ChangeGreatWorkObjectTourismModifier(object, negate(amount));
    return true;
}

// Linux XP2 RVA 0x234e0c0
bool AdjustPlayerAlwaysFullReligiousTourism::Initialize(const Arguments& args) {
    enable = args.enable;
    return true;
}

// Linux XP2 RVA 0x234e120
bool AdjustPlayerAlwaysFullReligiousTourism::Apply(PlayerCulture& player) const {
    player.SetAlwaysFullReligiousTourism(enable);
    return true;
}

// Linux XP2 RVA 0x234e140
bool AdjustPlayerAlwaysFullReligiousTourism::Remove(PlayerCulture& player) const {
    player.SetAlwaysFullReligiousTourism(!enable);
    return true;
}

// Linux XP2 RVA 0x23a7f40
bool AdjustPlayerTourismFromNationalParks::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7fc0
bool AdjustPlayerTourismFromNationalParks::Apply(culture_operations::NationalParks& parks, Int player) const {
    parks.ChangeTourismNationalParksModifier(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a7fe0
bool AdjustPlayerTourismFromNationalParks::Remove(culture_operations::NationalParks& parks, Int player) const {
    parks.ChangeTourismNationalParksModifier(player, negate(amount));
    return true;
}

// Linux XP2 RVA 0x234ad10
bool AdjustDistrictTourismChange::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234ad90
bool AdjustDistrictTourismChange::Apply(District& subject) const {
    subject.ChangeTourismChange(amount);
    return true;
}

// Linux XP2 RVA 0x234adb0
bool AdjustDistrictTourismChange::Remove(District& subject) const {
    subject.ChangeTourismChange(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cef40
bool AdjustCityImprovementTourism::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cefc0
bool AdjustCityImprovementTourism::Apply(City& subject) const {
    subject.ChangeImprovementTourismModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cefe0
bool AdjustCityImprovementTourism::Remove(City& subject) const {
    subject.ChangeImprovementTourismModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cf020
bool AdjustCityNationalParkTourism::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf0a0
bool AdjustCityNationalParkTourism::Apply(City& subject) const {
    subject.ChangeNationalParkTourismModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cf0c0
bool AdjustCityNationalParkTourism::Remove(City& subject) const {
    subject.ChangeNationalParkTourismModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cf510
bool AdjustCityTourismPerFeature::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf590
bool AdjustCityTourismPerFeature::Apply(City& subject) const {
    subject.ChangeTourismPerFeature(amount);
    return true;
}

// Linux XP2 RVA 0x23cf5b0
bool AdjustCityTourismPerFeature::Remove(City& subject) const {
    subject.ChangeTourismPerFeature(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cd2f0
bool AdjustAllGreatWorksTourismModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd370
bool AdjustAllGreatWorksTourismModifier::Apply(PlayerCulture& subject) const {
    subject.ChangeAllGreatWorksTourismReplacement(amount);
    return true;
}

// Linux XP2 RVA 0x23cd390
bool AdjustAllGreatWorksTourismModifier::Remove(PlayerCulture& subject) const {
    subject.ChangeAllGreatWorksTourismReplacement(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cd3d0
bool AdjustAllGreatWorksYieldsModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd450
bool AdjustAllGreatWorksYieldsModifier::Apply(PlayerCulture& subject) const {
    subject.ChangeAllGreatWorksYieldReplacement(amount);
    return true;
}

// Linux XP2 RVA 0x23cd470
bool AdjustAllGreatWorksYieldsModifier::Remove(PlayerCulture& subject) const {
    subject.ChangeAllGreatWorksYieldReplacement(negate(amount));
    return true;
}

// Linux XP2 RVA 0x234ff90
bool AdjustPlayerReligiousTourismReduction::Initialize(const Arguments& args) {
    modifier = args.modifier_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2350010
bool AdjustPlayerReligiousTourismReduction::Apply(PlayerCulture& subject) const {
    subject.ChangeReligiousTourismReduction(modifier);
    return true;
}

// Linux XP2 RVA 0x2350030
bool AdjustPlayerReligiousTourismReduction::Remove(PlayerCulture& subject) const {
    subject.ChangeReligiousTourismReduction(negate(modifier));
    return true;
}

// Linux XP2 RVA 0x2350d30
bool AdjustPlayerTourism::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2350db0
bool AdjustPlayerTourism::Apply(PlayerCulture& subject) const {
    subject.ChangeTourismModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2350dd0
bool AdjustPlayerTourism::Remove(PlayerCulture& subject) const {
    subject.ChangeTourismModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2351410
bool AdjustPlayerTradeRouteTourismModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2351490
bool AdjustPlayerTradeRouteTourismModifier::Apply(PlayerCulture& subject) const {
    subject.ChangeExtraTradeRouteTourismModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23514b0
bool AdjustPlayerTradeRouteTourismModifier::Remove(PlayerCulture& subject) const {
    subject.ChangeExtraTradeRouteTourismModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d3f10
bool AdjustPlayerOverallTourismReduction::Initialize(const Arguments& args) {
    modifier = args.modifier_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d3f90
bool AdjustPlayerOverallTourismReduction::Apply(PlayerCulture& subject) const {
    subject.ChangeOverallTourismReduction(modifier);
    return true;
}

// Linux XP2 RVA 0x23d3fb0
bool AdjustPlayerOverallTourismReduction::Remove(PlayerCulture& subject) const {
    subject.ChangeOverallTourismReduction(negate(modifier));
    return true;
}

} // namespace c6::tourism
