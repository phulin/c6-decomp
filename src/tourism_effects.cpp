#include "c6/tourism_effects.hpp"

#include "c6/culture_operations.hpp"
#include "c6/relics.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllGreatWorksTourismModifier
// XP2 pending 0x24373a0
c6::tourism::AdjustAllGreatWorksTourismModifier::~AdjustAllGreatWorksTourismModifier() {
    throw "TODO: reconstruct 0x24373a0";
}
// XP2 pending 0x25e43e0
c6::tourism::AdjustAllGreatWorksTourismModifier::AdjustAllGreatWorksTourismModifier() {
    throw "TODO: reconstruct 0x25e43e0";
}
// XP2 pending 0x23cd2d0
const char * c6::tourism::AdjustAllGreatWorksTourismModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23cd2d0";
}
// XP2 pending 0x23cd2e0
void c6::tourism::AdjustAllGreatWorksTourismModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cd2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllGreatWorksYieldsModifier
// XP2 pending 0x24373c0
c6::tourism::AdjustAllGreatWorksYieldsModifier::~AdjustAllGreatWorksYieldsModifier() {
    throw "TODO: reconstruct 0x24373c0";
}
// XP2 pending 0x25e4940
c6::tourism::AdjustAllGreatWorksYieldsModifier::AdjustAllGreatWorksYieldsModifier() {
    throw "TODO: reconstruct 0x25e4940";
}
// XP2 pending 0x23cd3b0
const char * c6::tourism::AdjustAllGreatWorksYieldsModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23cd3b0";
}
// XP2 pending 0x23cd3c0
void c6::tourism::AdjustAllGreatWorksYieldsModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cd3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots
// XP2 pending 0x2437490
c6::tourism::AdjustAutoThemedBuildingsWithXSlots::~AdjustAutoThemedBuildingsWithXSlots() {
    throw "TODO: reconstruct 0x2437490";
}
// XP2 pending 0x25e6450
c6::tourism::AdjustAutoThemedBuildingsWithXSlots::AdjustAutoThemedBuildingsWithXSlots() {
    throw "TODO: reconstruct 0x25e6450";
}
// XP2 pending 0x23cdce0
const char * c6::tourism::AdjustAutoThemedBuildingsWithXSlots::GetTypeName() {
    throw "TODO: reconstruct 0x23cdce0";
}
// XP2 pending 0x23cdcf0
void c6::tourism::AdjustAutoThemedBuildingsWithXSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cdcf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGreatWorkYield
// XP2 pending 0x24312a0
c6::tourism::AdjustCityGreatWorkYield::~AdjustCityGreatWorkYield() {
    throw "TODO: reconstruct 0x24312a0";
}
// XP2 pending 0x2473250
c6::tourism::AdjustCityGreatWorkYield::AdjustCityGreatWorkYield() {
    throw "TODO: reconstruct 0x2473250";
}
// XP2 pending 0x2346980
const char * c6::tourism::AdjustCityGreatWorkYield::GetTypeName() {
    throw "TODO: reconstruct 0x2346980";
}
// XP2 pending 0x2346990
void c6::tourism::AdjustCityGreatWorkYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2346990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGreenEnergyTourism
// XP2 pending 0x2437670
c6::tourism::AdjustCityGreenEnergyTourism::~AdjustCityGreenEnergyTourism() {
    throw "TODO: reconstruct 0x2437670";
}
// XP2 pending 0x25eb500
c6::tourism::AdjustCityGreenEnergyTourism::AdjustCityGreenEnergyTourism() {
    throw "TODO: reconstruct 0x25eb500";
}
// XP2 pending 0x23cee50
void c6::tourism::AdjustCityGreenEnergyTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cee50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityImprovementTourism
// XP2 pending 0x2437690
c6::tourism::AdjustCityImprovementTourism::~AdjustCityImprovementTourism() {
    throw "TODO: reconstruct 0x2437690";
}
// XP2 pending 0x25eba60
c6::tourism::AdjustCityImprovementTourism::AdjustCityImprovementTourism() {
    throw "TODO: reconstruct 0x25eba60";
}
// XP2 pending 0x23cef20
const char * c6::tourism::AdjustCityImprovementTourism::GetTypeName() {
    throw "TODO: reconstruct 0x23cef20";
}
// XP2 pending 0x23cef30
void c6::tourism::AdjustCityImprovementTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cef30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityNationalParkTourism
// XP2 pending 0x24376b0
c6::tourism::AdjustCityNationalParkTourism::~AdjustCityNationalParkTourism() {
    throw "TODO: reconstruct 0x24376b0";
}
// XP2 pending 0x25ebfc0
c6::tourism::AdjustCityNationalParkTourism::AdjustCityNationalParkTourism() {
    throw "TODO: reconstruct 0x25ebfc0";
}
// XP2 pending 0x23cf000
const char * c6::tourism::AdjustCityNationalParkTourism::GetTypeName() {
    throw "TODO: reconstruct 0x23cf000";
}
// XP2 pending 0x23cf010
void c6::tourism::AdjustCityNationalParkTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTourism
// XP2 pending 0x2435c90
c6::tourism::AdjustCityTourism::~AdjustCityTourism() {
    throw "TODO: reconstruct 0x2435c90";
}
// XP2 pending 0x257edd0
c6::tourism::AdjustCityTourism::AdjustCityTourism() {
    throw "TODO: reconstruct 0x257edd0";
}
// XP2 pending 0x23a3c10
const char * c6::tourism::AdjustCityTourism::GetTypeName() {
    throw "TODO: reconstruct 0x23a3c10";
}
// XP2 pending 0x23a3c20
void c6::tourism::AdjustCityTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTourismLateEras
// XP2 pending 0x2431500
c6::tourism::AdjustCityTourismLateEras::~AdjustCityTourismLateEras() {
    throw "TODO: reconstruct 0x2431500";
}
// XP2 pending 0x2479a10
c6::tourism::AdjustCityTourismLateEras::AdjustCityTourismLateEras() {
    throw "TODO: reconstruct 0x2479a10";
}
// XP2 pending 0x2347f10
const char * c6::tourism::AdjustCityTourismLateEras::GetTypeName() {
    throw "TODO: reconstruct 0x2347f10";
}
// XP2 pending 0x2347f20
void c6::tourism::AdjustCityTourismLateEras::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2347f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTourismPerFeature
// XP2 pending 0x2437770
c6::tourism::AdjustCityTourismPerFeature::~AdjustCityTourismPerFeature() {
    throw "TODO: reconstruct 0x2437770";
}
// XP2 pending 0x25edfc0
c6::tourism::AdjustCityTourismPerFeature::AdjustCityTourismPerFeature() {
    throw "TODO: reconstruct 0x25edfc0";
}
// XP2 pending 0x23cf4f0
const char * c6::tourism::AdjustCityTourismPerFeature::GetTypeName() {
    throw "TODO: reconstruct 0x23cf4f0";
}
// XP2 pending 0x23cf500
void c6::tourism::AdjustCityTourismPerFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictTourismChange
// XP2 pending 0x24319c0
c6::tourism::AdjustDistrictTourismChange::~AdjustDistrictTourismChange() {
    throw "TODO: reconstruct 0x24319c0";
}
// XP2 pending 0x2484970
c6::tourism::AdjustDistrictTourismChange::AdjustDistrictTourismChange() {
    throw "TODO: reconstruct 0x2484970";
}
// XP2 pending 0x234acf0
const char * c6::tourism::AdjustDistrictTourismChange::GetTypeName() {
    throw "TODO: reconstruct 0x234acf0";
}
// XP2 pending 0x234ad00
void c6::tourism::AdjustDistrictTourismChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234ad00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraGreatWorkSlots
// XP2 pending 0x2431b00
c6::tourism::AdjustExtraGreatWorkSlots::~AdjustExtraGreatWorkSlots() {
    throw "TODO: reconstruct 0x2431b00";
}
// XP2 pending 0x2487f30
c6::tourism::AdjustExtraGreatWorkSlots::AdjustExtraGreatWorkSlots() {
    throw "TODO: reconstruct 0x2487f30";
}
// XP2 pending 0x234b6c0
const char * c6::tourism::AdjustExtraGreatWorkSlots::GetTypeName() {
    throw "TODO: reconstruct 0x234b6c0";
}
// XP2 pending 0x234b6d0
void c6::tourism::AdjustExtraGreatWorkSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234b6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatWorkObjectNoTourism
// XP2 pending 0x2437a40
c6::tourism::AdjustGreatWorkObjectNoTourism::~AdjustGreatWorkObjectNoTourism() {
    throw "TODO: reconstruct 0x2437a40";
}
// XP2 pending 0x25f5310
c6::tourism::AdjustGreatWorkObjectNoTourism::AdjustGreatWorkObjectNoTourism() {
    throw "TODO: reconstruct 0x25f5310";
}
// XP2 pending 0x23d12a0
const char * c6::tourism::AdjustGreatWorkObjectNoTourism::GetTypeName() {
    throw "TODO: reconstruct 0x23d12a0";
}
// XP2 pending 0x23d12b0
void c6::tourism::AdjustGreatWorkObjectNoTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d12b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatWorkObjectTourismModifier
// XP2 pending 0x2437a60
c6::tourism::AdjustGreatWorkObjectTourismModifier::~AdjustGreatWorkObjectTourismModifier() {
    throw "TODO: reconstruct 0x2437a60";
}
// XP2 pending 0x25f5870
c6::tourism::AdjustGreatWorkObjectTourismModifier::AdjustGreatWorkObjectTourismModifier() {
    throw "TODO: reconstruct 0x25f5870";
}
// XP2 pending 0x23d13b0
const char * c6::tourism::AdjustGreatWorkObjectTourismModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23d13b0";
}
// XP2 pending 0x23d13c0
void c6::tourism::AdjustGreatWorkObjectTourismModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d13c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism
// XP2 pending 0x2431fa0
c6::tourism::AdjustPlayerAlwaysFullReligiousTourism::~AdjustPlayerAlwaysFullReligiousTourism() {
    throw "TODO: reconstruct 0x2431fa0";
}
// XP2 pending 0x2492c00
c6::tourism::AdjustPlayerAlwaysFullReligiousTourism::AdjustPlayerAlwaysFullReligiousTourism() {
    throw "TODO: reconstruct 0x2492c00";
}
// XP2 pending 0x234e0a0
const char * c6::tourism::AdjustPlayerAlwaysFullReligiousTourism::GetTypeName() {
    throw "TODO: reconstruct 0x234e0a0";
}
// XP2 pending 0x234e0b0
void c6::tourism::AdjustPlayerAlwaysFullReligiousTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAutoThemedBuilding
// XP2 pending 0x2431fc0
c6::tourism::AdjustPlayerAutoThemedBuilding::~AdjustPlayerAutoThemedBuilding() {
    throw "TODO: reconstruct 0x2431fc0";
}
// XP2 pending 0x2493160
c6::tourism::AdjustPlayerAutoThemedBuilding::AdjustPlayerAutoThemedBuilding() {
    throw "TODO: reconstruct 0x2493160";
}
// XP2 pending 0x234e170
const char * c6::tourism::AdjustPlayerAutoThemedBuilding::GetTypeName() {
    throw "TODO: reconstruct 0x234e170";
}
// XP2 pending 0x234e180
void c6::tourism::AdjustPlayerAutoThemedBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOverallTourismReduction
// XP2 pending 0x2437ee0
c6::tourism::AdjustPlayerOverallTourismReduction::~AdjustPlayerOverallTourismReduction() {
    throw "TODO: reconstruct 0x2437ee0";
}
// XP2 pending 0x26015b0
c6::tourism::AdjustPlayerOverallTourismReduction::AdjustPlayerOverallTourismReduction() {
    throw "TODO: reconstruct 0x26015b0";
}
// XP2 pending 0x23d3ef0
const char * c6::tourism::AdjustPlayerOverallTourismReduction::GetTypeName() {
    throw "TODO: reconstruct 0x23d3ef0";
}
// XP2 pending 0x23d3f00
void c6::tourism::AdjustPlayerOverallTourismReduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d3f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerReligiousTourismReduction
// XP2 pending 0x2432330
c6::tourism::AdjustPlayerReligiousTourismReduction::~AdjustPlayerReligiousTourismReduction() {
    throw "TODO: reconstruct 0x2432330";
}
// XP2 pending 0x249bf70
c6::tourism::AdjustPlayerReligiousTourismReduction::AdjustPlayerReligiousTourismReduction() {
    throw "TODO: reconstruct 0x249bf70";
}
// XP2 pending 0x234ff70
const char * c6::tourism::AdjustPlayerReligiousTourismReduction::GetTypeName() {
    throw "TODO: reconstruct 0x234ff70";
}
// XP2 pending 0x234ff80
void c6::tourism::AdjustPlayerReligiousTourismReduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234ff80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTourism
// XP2 pending 0x2432450
c6::tourism::AdjustPlayerTourism::~AdjustPlayerTourism() {
    throw "TODO: reconstruct 0x2432450";
}
// XP2 pending 0x249e580
c6::tourism::AdjustPlayerTourism::AdjustPlayerTourism() {
    throw "TODO: reconstruct 0x249e580";
}
// XP2 pending 0x2350cf0
const char * c6::tourism::AdjustPlayerTourism::GetTypeName() {
    throw "TODO: reconstruct 0x2350cf0";
}
// XP2 pending 0x2350d00
void c6::tourism::AdjustPlayerTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2350d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTourismFromNationalParks
// XP2 pending 0x2436350
c6::tourism::AdjustPlayerTourismFromNationalParks::~AdjustPlayerTourismFromNationalParks() {
    throw "TODO: reconstruct 0x2436350";
}
// XP2 pending 0x2590190
c6::tourism::AdjustPlayerTourismFromNationalParks::AdjustPlayerTourismFromNationalParks() {
    throw "TODO: reconstruct 0x2590190";
}
// XP2 pending 0x23a7f00
const char * c6::tourism::AdjustPlayerTourismFromNationalParks::GetTypeName() {
    throw "TODO: reconstruct 0x23a7f00";
}
// XP2 pending 0x23a7f10
void c6::tourism::AdjustPlayerTourismFromNationalParks::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a7f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier
// XP2 pending 0x24324f0
c6::tourism::AdjustPlayerTradeRouteTourismModifier::~AdjustPlayerTradeRouteTourismModifier() {
    throw "TODO: reconstruct 0x24324f0";
}
// XP2 pending 0x24a0160
c6::tourism::AdjustPlayerTradeRouteTourismModifier::AdjustPlayerTradeRouteTourismModifier() {
    throw "TODO: reconstruct 0x24a0160";
}
// XP2 pending 0x23513f0
const char * c6::tourism::AdjustPlayerTradeRouteTourismModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23513f0";
}
// XP2 pending 0x2351400
void c6::tourism::AdjustPlayerTradeRouteTourismModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2351400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerGreatWorkInCity
// XP2 pending 0x2434ab0
c6::tourism::GrantYieldPerGreatWorkInCity::~GrantYieldPerGreatWorkInCity() {
    throw "TODO: reconstruct 0x2434ab0";
}
// XP2 pending 0x24f3b20
c6::tourism::GrantYieldPerGreatWorkInCity::GrantYieldPerGreatWorkInCity() {
    throw "TODO: reconstruct 0x24f3b20";
}
// XP2 pending 0x236f2e0
const char * c6::tourism::GrantYieldPerGreatWorkInCity::GetTypeName() {
    throw "TODO: reconstruct 0x236f2e0";
}
// XP2 pending 0x236f2f0
void c6::tourism::GrantYieldPerGreatWorkInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236f2f0";
}
#endif // XP2 scaffold
