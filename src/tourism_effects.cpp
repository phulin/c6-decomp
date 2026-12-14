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
    /* XP2 assembly
    0x24373a0: push   rbx
    0x24373a1: mov    rbx,rdi
    0x24373a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24373a9: mov    rdi,rbx
    0x24373ac: pop    rbx
    0x24373ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24373a0";
}
// XP2 pending 0x25e43e0
c6::tourism::AdjustAllGreatWorksTourismModifier::AdjustAllGreatWorksTourismModifier() {
    /* XP2 assembly
    0x25e43e0: push   rbx
    0x25e43e1: mov    rbx,rdi
    0x25e43e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e43e9: mov    rax,QWORD PTR [rip+0x15262a0]        # 3b0a690 <vtable for GameEffects::Effects::AdjustAllGreatWorksTourismModifier+0xb2738>
    0x25e43f0: add    rax,0x10
    0x25e43f4: mov    QWORD PTR [rbx],rax
    0x25e43f7: pop    rbx
    0x25e43f8: ret
    */
    throw "TODO: reconstruct 0x25e43e0";
}
// XP2 pending 0x23cd2d0
const char * c6::tourism::AdjustAllGreatWorksTourismModifier::GetTypeName() {
    /* XP2 assembly
    0x23cd2d0: lea    rax,[rip+0xad4d6a]        # 2ea2041 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc911>
    0x23cd2d7: ret
    */
    throw "TODO: reconstruct 0x23cd2d0";
}
// XP2 pending 0x23cd2e0
void c6::tourism::AdjustAllGreatWorksTourismModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd2e0: ret
    */
    throw "TODO: reconstruct 0x23cd2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllGreatWorksYieldsModifier
// XP2 pending 0x24373c0
c6::tourism::AdjustAllGreatWorksYieldsModifier::~AdjustAllGreatWorksYieldsModifier() {
    /* XP2 assembly
    0x24373c0: push   rbx
    0x24373c1: mov    rbx,rdi
    0x24373c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24373c9: mov    rdi,rbx
    0x24373cc: pop    rbx
    0x24373cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24373c0";
}
// XP2 pending 0x25e4940
c6::tourism::AdjustAllGreatWorksYieldsModifier::AdjustAllGreatWorksYieldsModifier() {
    /* XP2 assembly
    0x25e4940: push   rbx
    0x25e4941: mov    rbx,rdi
    0x25e4944: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e4949: mov    rax,QWORD PTR [rip+0x1522b80]        # 3b074d0 <vtable for GameEffects::Effects::AdjustAllGreatWorksYieldsModifier+0xaf4d8>
    0x25e4950: add    rax,0x10
    0x25e4954: mov    QWORD PTR [rbx],rax
    0x25e4957: pop    rbx
    0x25e4958: ret
    */
    throw "TODO: reconstruct 0x25e4940";
}
// XP2 pending 0x23cd3b0
const char * c6::tourism::AdjustAllGreatWorksYieldsModifier::GetTypeName() {
    /* XP2 assembly
    0x23cd3b0: lea    rax,[rip+0xad4cb9]        # 2ea2070 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc940>
    0x23cd3b7: ret
    */
    throw "TODO: reconstruct 0x23cd3b0";
}
// XP2 pending 0x23cd3c0
void c6::tourism::AdjustAllGreatWorksYieldsModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd3c0: ret
    */
    throw "TODO: reconstruct 0x23cd3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots
// XP2 pending 0x2437490
c6::tourism::AdjustAutoThemedBuildingsWithXSlots::~AdjustAutoThemedBuildingsWithXSlots() {
    /* XP2 assembly
    0x2437490: push   rbx
    0x2437491: mov    rbx,rdi
    0x2437494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437499: mov    rdi,rbx
    0x243749c: pop    rbx
    0x243749d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437490";
}
// XP2 pending 0x25e6450
c6::tourism::AdjustAutoThemedBuildingsWithXSlots::AdjustAutoThemedBuildingsWithXSlots() {
    /* XP2 assembly
    0x25e6450: push   rbx
    0x25e6451: mov    rbx,rdi
    0x25e6454: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e6459: mov    rax,QWORD PTR [rip+0x1522d98]        # 3b091f8 <vtable for GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots+0xb0ef0>
    0x25e6460: add    rax,0x10
    0x25e6464: mov    QWORD PTR [rbx],rax
    0x25e6467: pop    rbx
    0x25e6468: ret
    */
    throw "TODO: reconstruct 0x25e6450";
}
// XP2 pending 0x23cdce0
const char * c6::tourism::AdjustAutoThemedBuildingsWithXSlots::GetTypeName() {
    /* XP2 assembly
    0x23cdce0: lea    rax,[rip+0xad4429]        # 2ea2110 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc9e0>
    0x23cdce7: ret
    */
    throw "TODO: reconstruct 0x23cdce0";
}
// XP2 pending 0x23cdcf0
void c6::tourism::AdjustAutoThemedBuildingsWithXSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cdcf0: ret
    */
    throw "TODO: reconstruct 0x23cdcf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGreatWorkYield
// XP2 pending 0x24312a0
c6::tourism::AdjustCityGreatWorkYield::~AdjustCityGreatWorkYield() {
    /* XP2 assembly
    0x24312a0: push   rbx
    0x24312a1: mov    rbx,rdi
    0x24312a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24312a9: mov    rdi,rbx
    0x24312ac: pop    rbx
    0x24312ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24312a0";
}
// XP2 pending 0x2473250
c6::tourism::AdjustCityGreatWorkYield::AdjustCityGreatWorkYield() {
    /* XP2 assembly
    0x2473250: push   rbx
    0x2473251: mov    rbx,rdi
    0x2473254: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2473259: mov    rax,QWORD PTR [rip+0x16a48e8]        # 3b17b48 <vtable for GameEffects::Effects::AdjustCityGreatWorkYield+0xdceb0>
    0x2473260: add    rax,0x10
    0x2473264: mov    QWORD PTR [rbx],rax
    0x2473267: pop    rbx
    0x2473268: ret
    */
    throw "TODO: reconstruct 0x2473250";
}
// XP2 pending 0x2346980
const char * c6::tourism::AdjustCityGreatWorkYield::GetTypeName() {
    /* XP2 assembly
    0x2346980: lea    rax,[rip+0xb50a3d]        # 2e973c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c94>
    0x2346987: ret
    */
    throw "TODO: reconstruct 0x2346980";
}
// XP2 pending 0x2346990
void c6::tourism::AdjustCityGreatWorkYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346990: ret
    */
    throw "TODO: reconstruct 0x2346990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGreenEnergyTourism
// XP2 pending 0x2437670
c6::tourism::AdjustCityGreenEnergyTourism::~AdjustCityGreenEnergyTourism() {
    /* XP2 assembly
    0x2437670: push   rbx
    0x2437671: mov    rbx,rdi
    0x2437674: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437679: mov    rdi,rbx
    0x243767c: pop    rbx
    0x243767d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437670";
}
// XP2 pending 0x25eb500
c6::tourism::AdjustCityGreenEnergyTourism::AdjustCityGreenEnergyTourism() {
    /* XP2 assembly
    0x25eb500: push   rbx
    0x25eb501: mov    rbx,rdi
    0x25eb504: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eb509: mov    rax,QWORD PTR [rip+0x152cba0]        # 3b180b0 <vtable for GameEffects::Effects::AdjustCityGreenEnergyTourism+0xbf458>
    0x25eb510: add    rax,0x10
    0x25eb514: mov    QWORD PTR [rbx],rax
    0x25eb517: pop    rbx
    0x25eb518: ret
    */
    throw "TODO: reconstruct 0x25eb500";
}
// XP2 pending 0x23cee50
void c6::tourism::AdjustCityGreenEnergyTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cee50: ret
    */
    throw "TODO: reconstruct 0x23cee50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityImprovementTourism
// XP2 pending 0x2437690
c6::tourism::AdjustCityImprovementTourism::~AdjustCityImprovementTourism() {
    /* XP2 assembly
    0x2437690: push   rbx
    0x2437691: mov    rbx,rdi
    0x2437694: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437699: mov    rdi,rbx
    0x243769c: pop    rbx
    0x243769d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437690";
}
// XP2 pending 0x25eba60
c6::tourism::AdjustCityImprovementTourism::AdjustCityImprovementTourism() {
    /* XP2 assembly
    0x25eba60: push   rbx
    0x25eba61: mov    rbx,rdi
    0x25eba64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eba69: mov    rax,QWORD PTR [rip+0x152f8f8]        # 3b1b368 <vtable for GameEffects::Effects::AdjustCityImprovementTourism+0xc2670>
    0x25eba70: add    rax,0x10
    0x25eba74: mov    QWORD PTR [rbx],rax
    0x25eba77: pop    rbx
    0x25eba78: ret
    */
    throw "TODO: reconstruct 0x25eba60";
}
// XP2 pending 0x23cef20
const char * c6::tourism::AdjustCityImprovementTourism::GetTypeName() {
    /* XP2 assembly
    0x23cef20: lea    rax,[rip+0xa431e6]        # 2e1210d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x65d>
    0x23cef27: ret
    */
    throw "TODO: reconstruct 0x23cef20";
}
// XP2 pending 0x23cef30
void c6::tourism::AdjustCityImprovementTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cef30: ret
    */
    throw "TODO: reconstruct 0x23cef30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityNationalParkTourism
// XP2 pending 0x24376b0
c6::tourism::AdjustCityNationalParkTourism::~AdjustCityNationalParkTourism() {
    /* XP2 assembly
    0x24376b0: push   rbx
    0x24376b1: mov    rbx,rdi
    0x24376b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24376b9: mov    rdi,rbx
    0x24376bc: pop    rbx
    0x24376bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24376b0";
}
// XP2 pending 0x25ebfc0
c6::tourism::AdjustCityNationalParkTourism::AdjustCityNationalParkTourism() {
    /* XP2 assembly
    0x25ebfc0: push   rbx
    0x25ebfc1: mov    rbx,rdi
    0x25ebfc4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ebfc9: mov    rax,QWORD PTR [rip+0x1533c70]        # 3b1fc40 <vtable for GameEffects::Effects::AdjustCityNationalParkTourism+0xc6ea8>
    0x25ebfd0: add    rax,0x10
    0x25ebfd4: mov    QWORD PTR [rbx],rax
    0x25ebfd7: pop    rbx
    0x25ebfd8: ret
    */
    throw "TODO: reconstruct 0x25ebfc0";
}
// XP2 pending 0x23cf000
const char * c6::tourism::AdjustCityNationalParkTourism::GetTypeName() {
    /* XP2 assembly
    0x23cf000: lea    rax,[rip+0xad32ee]        # 2ea22f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcbc5>
    0x23cf007: ret
    */
    throw "TODO: reconstruct 0x23cf000";
}
// XP2 pending 0x23cf010
void c6::tourism::AdjustCityNationalParkTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf010: ret
    */
    throw "TODO: reconstruct 0x23cf010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTourism
// XP2 pending 0x2435c90
c6::tourism::AdjustCityTourism::~AdjustCityTourism() {
    /* XP2 assembly
    0x2435c90: push   rbx
    0x2435c91: mov    rbx,rdi
    0x2435c94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c99: mov    rdi,rbx
    0x2435c9c: pop    rbx
    0x2435c9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435c90";
}
// XP2 pending 0x257edd0
c6::tourism::AdjustCityTourism::AdjustCityTourism() {
    /* XP2 assembly
    0x257edd0: push   rbx
    0x257edd1: mov    rbx,rdi
    0x257edd4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x257edd9: mov    rax,QWORD PTR [rip+0x158ec90]        # 3b0da70 <vtable for GameEffects::Effects::AdjustCityTourism+0xbc778>
    0x257ede0: add    rax,0x10
    0x257ede4: mov    QWORD PTR [rbx],rax
    0x257ede7: pop    rbx
    0x257ede8: ret
    */
    throw "TODO: reconstruct 0x257edd0";
}
// XP2 pending 0x23a3c10
const char * c6::tourism::AdjustCityTourism::GetTypeName() {
    /* XP2 assembly
    0x23a3c10: lea    rax,[rip+0xa6e4db]        # 2e120f2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x642>
    0x23a3c17: ret
    */
    throw "TODO: reconstruct 0x23a3c10";
}
// XP2 pending 0x23a3c20
void c6::tourism::AdjustCityTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3c20: ret
    */
    throw "TODO: reconstruct 0x23a3c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTourismLateEras
// XP2 pending 0x2431500
c6::tourism::AdjustCityTourismLateEras::~AdjustCityTourismLateEras() {
    /* XP2 assembly
    0x2431500: push   rbx
    0x2431501: mov    rbx,rdi
    0x2431504: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431509: mov    rdi,rbx
    0x243150c: pop    rbx
    0x243150d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431500";
}
// XP2 pending 0x2479a10
c6::tourism::AdjustCityTourismLateEras::AdjustCityTourismLateEras() {
    /* XP2 assembly
    0x2479a10: push   rbx
    0x2479a11: mov    rbx,rdi
    0x2479a14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2479a19: mov    rax,QWORD PTR [rip+0x16a47a0]        # 3b1e1c0 <vtable for GameEffects::Effects::AdjustCityTourismLateEras+0xe2948>
    0x2479a20: add    rax,0x10
    0x2479a24: mov    QWORD PTR [rbx],rax
    0x2479a27: pop    rbx
    0x2479a28: ret
    */
    throw "TODO: reconstruct 0x2479a10";
}
// XP2 pending 0x2347f10
const char * c6::tourism::AdjustCityTourismLateEras::GetTypeName() {
    /* XP2 assembly
    0x2347f10: lea    rax,[rip+0xaca21d]        # 2e12134 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x684>
    0x2347f17: ret
    */
    throw "TODO: reconstruct 0x2347f10";
}
// XP2 pending 0x2347f20
void c6::tourism::AdjustCityTourismLateEras::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347f20: ret
    */
    throw "TODO: reconstruct 0x2347f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTourismPerFeature
// XP2 pending 0x2437770
c6::tourism::AdjustCityTourismPerFeature::~AdjustCityTourismPerFeature() {
    /* XP2 assembly
    0x2437770: push   rbx
    0x2437771: mov    rbx,rdi
    0x2437774: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437779: mov    rdi,rbx
    0x243777c: pop    rbx
    0x243777d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437770";
}
// XP2 pending 0x25edfc0
c6::tourism::AdjustCityTourismPerFeature::AdjustCityTourismPerFeature() {
    /* XP2 assembly
    0x25edfc0: push   rbx
    0x25edfc1: mov    rbx,rdi
    0x25edfc4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25edfc9: mov    rax,QWORD PTR [rip+0x151da38]        # 3b0ba08 <vtable for GameEffects::Effects::AdjustCityTourismPerFeature+0xb28b0>
    0x25edfd0: add    rax,0x10
    0x25edfd4: mov    QWORD PTR [rbx],rax
    0x25edfd7: pop    rbx
    0x25edfd8: ret
    */
    throw "TODO: reconstruct 0x25edfc0";
}
// XP2 pending 0x23cf4f0
const char * c6::tourism::AdjustCityTourismPerFeature::GetTypeName() {
    /* XP2 assembly
    0x23cf4f0: lea    rax,[rip+0xa42c62]        # 2e12159 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a9>
    0x23cf4f7: ret
    */
    throw "TODO: reconstruct 0x23cf4f0";
}
// XP2 pending 0x23cf500
void c6::tourism::AdjustCityTourismPerFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf500: ret
    */
    throw "TODO: reconstruct 0x23cf500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictTourismChange
// XP2 pending 0x24319c0
c6::tourism::AdjustDistrictTourismChange::~AdjustDistrictTourismChange() {
    /* XP2 assembly
    0x24319c0: push   rbx
    0x24319c1: mov    rbx,rdi
    0x24319c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24319c9: mov    rdi,rbx
    0x24319cc: pop    rbx
    0x24319cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24319c0";
}
// XP2 pending 0x2484970
c6::tourism::AdjustDistrictTourismChange::AdjustDistrictTourismChange() {
    /* XP2 assembly
    0x2484970: push   rbx
    0x2484971: mov    rbx,rdi
    0x2484974: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2484979: mov    rax,QWORD PTR [rip+0x1685a28]        # 3b0a3a8 <vtable for GameEffects::Effects::AdjustDistrictTourismChange+0xcd720>
    0x2484980: add    rax,0x10
    0x2484984: mov    QWORD PTR [rbx],rax
    0x2484987: pop    rbx
    0x2484988: ret
    */
    throw "TODO: reconstruct 0x2484970";
}
// XP2 pending 0x234acf0
const char * c6::tourism::AdjustDistrictTourismChange::GetTypeName() {
    /* XP2 assembly
    0x234acf0: lea    rax,[rip+0xb4ccc2]        # 2e979b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2289>
    0x234acf7: ret
    */
    throw "TODO: reconstruct 0x234acf0";
}
// XP2 pending 0x234ad00
void c6::tourism::AdjustDistrictTourismChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ad00: ret
    */
    throw "TODO: reconstruct 0x234ad00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraGreatWorkSlots
// XP2 pending 0x2431b00
c6::tourism::AdjustExtraGreatWorkSlots::~AdjustExtraGreatWorkSlots() {
    /* XP2 assembly
    0x2431b00: push   rbx
    0x2431b01: mov    rbx,rdi
    0x2431b04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431b09: mov    rdi,rbx
    0x2431b0c: pop    rbx
    0x2431b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431b00";
}
// XP2 pending 0x2487f30
c6::tourism::AdjustExtraGreatWorkSlots::AdjustExtraGreatWorkSlots() {
    /* XP2 assembly
    0x2487f30: push   rbx
    0x2487f31: mov    rbx,rdi
    0x2487f34: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2487f39: mov    rax,QWORD PTR [rip+0x1684fc8]        # 3b0cf08 <vtable for GameEffects::Effects::AdjustExtraGreatWorkSlots+0xcfc40>
    0x2487f40: add    rax,0x10
    0x2487f44: mov    QWORD PTR [rbx],rax
    0x2487f47: pop    rbx
    0x2487f48: ret
    */
    throw "TODO: reconstruct 0x2487f30";
}
// XP2 pending 0x234b6c0
const char * c6::tourism::AdjustExtraGreatWorkSlots::GetTypeName() {
    /* XP2 assembly
    0x234b6c0: lea    rax,[rip+0xb4c437]        # 2e97afe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23ce>
    0x234b6c7: ret
    */
    throw "TODO: reconstruct 0x234b6c0";
}
// XP2 pending 0x234b6d0
void c6::tourism::AdjustExtraGreatWorkSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b6d0: ret
    */
    throw "TODO: reconstruct 0x234b6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatWorkObjectNoTourism
// XP2 pending 0x2437a40
c6::tourism::AdjustGreatWorkObjectNoTourism::~AdjustGreatWorkObjectNoTourism() {
    /* XP2 assembly
    0x2437a40: push   rbx
    0x2437a41: mov    rbx,rdi
    0x2437a44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437a49: mov    rdi,rbx
    0x2437a4c: pop    rbx
    0x2437a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437a40";
}
// XP2 pending 0x25f5310
c6::tourism::AdjustGreatWorkObjectNoTourism::AdjustGreatWorkObjectNoTourism() {
    /* XP2 assembly
    0x25f5310: push   rbx
    0x25f5311: mov    rbx,rdi
    0x25f5314: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f5319: mov    rax,QWORD PTR [rip+0x151e5f8]        # 3b13918 <vtable for GameEffects::Effects::AdjustGreatWorkObjectNoTourism+0xb9ab0>
    0x25f5320: add    rax,0x10
    0x25f5324: mov    QWORD PTR [rbx],rax
    0x25f5327: pop    rbx
    0x25f5328: ret
    */
    throw "TODO: reconstruct 0x25f5310";
}
// XP2 pending 0x23d12a0
const char * c6::tourism::AdjustGreatWorkObjectNoTourism::GetTypeName() {
    /* XP2 assembly
    0x23d12a0: lea    rax,[rip+0xad18dc]        # 2ea2b83 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd453>
    0x23d12a7: ret
    */
    throw "TODO: reconstruct 0x23d12a0";
}
// XP2 pending 0x23d12b0
void c6::tourism::AdjustGreatWorkObjectNoTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d12b0: ret
    */
    throw "TODO: reconstruct 0x23d12b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatWorkObjectTourismModifier
// XP2 pending 0x2437a60
c6::tourism::AdjustGreatWorkObjectTourismModifier::~AdjustGreatWorkObjectTourismModifier() {
    /* XP2 assembly
    0x2437a60: push   rbx
    0x2437a61: mov    rbx,rdi
    0x2437a64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437a69: mov    rdi,rbx
    0x2437a6c: pop    rbx
    0x2437a6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437a60";
}
// XP2 pending 0x25f5870
c6::tourism::AdjustGreatWorkObjectTourismModifier::AdjustGreatWorkObjectTourismModifier() {
    /* XP2 assembly
    0x25f5870: push   rbx
    0x25f5871: mov    rbx,rdi
    0x25f5874: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f5879: mov    rax,QWORD PTR [rip+0x1522048]        # 3b178c8 <vtable for GameEffects::Effects::AdjustGreatWorkObjectTourismModifier+0xbd9c0>
    0x25f5880: add    rax,0x10
    0x25f5884: mov    QWORD PTR [rbx],rax
    0x25f5887: pop    rbx
    0x25f5888: ret
    */
    throw "TODO: reconstruct 0x25f5870";
}
// XP2 pending 0x23d13b0
const char * c6::tourism::AdjustGreatWorkObjectTourismModifier::GetTypeName() {
    /* XP2 assembly
    0x23d13b0: lea    rax,[rip+0xad1801]        # 2ea2bb8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd488>
    0x23d13b7: ret
    */
    throw "TODO: reconstruct 0x23d13b0";
}
// XP2 pending 0x23d13c0
void c6::tourism::AdjustGreatWorkObjectTourismModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d13c0: ret
    */
    throw "TODO: reconstruct 0x23d13c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism
// XP2 pending 0x2431fa0
c6::tourism::AdjustPlayerAlwaysFullReligiousTourism::~AdjustPlayerAlwaysFullReligiousTourism() {
    /* XP2 assembly
    0x2431fa0: push   rbx
    0x2431fa1: mov    rbx,rdi
    0x2431fa4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431fa9: mov    rdi,rbx
    0x2431fac: pop    rbx
    0x2431fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431fa0";
}
// XP2 pending 0x2492c00
c6::tourism::AdjustPlayerAlwaysFullReligiousTourism::AdjustPlayerAlwaysFullReligiousTourism() {
    /* XP2 assembly
    0x2492c00: push   rbx
    0x2492c01: mov    rbx,rdi
    0x2492c04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2492c09: mov    rax,QWORD PTR [rip+0x1687c50]        # 3b1a860 <vtable for GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism+0xdc1a8>
    0x2492c10: add    rax,0x10
    0x2492c14: mov    QWORD PTR [rbx],rax
    0x2492c17: pop    rbx
    0x2492c18: ret
    */
    throw "TODO: reconstruct 0x2492c00";
}
// XP2 pending 0x234e0a0
const char * c6::tourism::AdjustPlayerAlwaysFullReligiousTourism::GetTypeName() {
    /* XP2 assembly
    0x234e0a0: lea    rax,[rip+0xac4714]        # 2e127bb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd0b>
    0x234e0a7: ret
    */
    throw "TODO: reconstruct 0x234e0a0";
}
// XP2 pending 0x234e0b0
void c6::tourism::AdjustPlayerAlwaysFullReligiousTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e0b0: ret
    */
    throw "TODO: reconstruct 0x234e0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAutoThemedBuilding
// XP2 pending 0x2431fc0
c6::tourism::AdjustPlayerAutoThemedBuilding::~AdjustPlayerAutoThemedBuilding() {
    /* XP2 assembly
    0x2431fc0: push   rbx
    0x2431fc1: mov    rbx,rdi
    0x2431fc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431fc9: mov    rdi,rbx
    0x2431fcc: pop    rbx
    0x2431fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431fc0";
}
// XP2 pending 0x2493160
c6::tourism::AdjustPlayerAutoThemedBuilding::AdjustPlayerAutoThemedBuilding() {
    /* XP2 assembly
    0x2493160: push   rbx
    0x2493161: mov    rbx,rdi
    0x2493164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2493169: mov    rax,QWORD PTR [rip+0x167b5a8]        # 3b0e718 <vtable for GameEffects::Effects::AdjustPlayerAutoThemedBuilding+0xcffc0>
    0x2493170: add    rax,0x10
    0x2493174: mov    QWORD PTR [rbx],rax
    0x2493177: pop    rbx
    0x2493178: ret
    */
    throw "TODO: reconstruct 0x2493160";
}
// XP2 pending 0x234e170
const char * c6::tourism::AdjustPlayerAutoThemedBuilding::GetTypeName() {
    /* XP2 assembly
    0x234e170: lea    rax,[rip+0xb49d0e]        # 2e97e85 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2755>
    0x234e177: ret
    */
    throw "TODO: reconstruct 0x234e170";
}
// XP2 pending 0x234e180
void c6::tourism::AdjustPlayerAutoThemedBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e180: ret
    */
    throw "TODO: reconstruct 0x234e180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOverallTourismReduction
// XP2 pending 0x2437ee0
c6::tourism::AdjustPlayerOverallTourismReduction::~AdjustPlayerOverallTourismReduction() {
    /* XP2 assembly
    0x2437ee0: push   rbx
    0x2437ee1: mov    rbx,rdi
    0x2437ee4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ee9: mov    rdi,rbx
    0x2437eec: pop    rbx
    0x2437eed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437ee0";
}
// XP2 pending 0x26015b0
c6::tourism::AdjustPlayerOverallTourismReduction::AdjustPlayerOverallTourismReduction() {
    /* XP2 assembly
    0x26015b0: push   rbx
    0x26015b1: mov    rbx,rdi
    0x26015b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26015b9: mov    rax,QWORD PTR [rip+0x1513230]        # 3b147f0 <vtable for GameEffects::Effects::AdjustPlayerOverallTourismReduction+0xb92e8>
    0x26015c0: add    rax,0x10
    0x26015c4: mov    QWORD PTR [rbx],rax
    0x26015c7: pop    rbx
    0x26015c8: ret
    */
    throw "TODO: reconstruct 0x26015b0";
}
// XP2 pending 0x23d3ef0
const char * c6::tourism::AdjustPlayerOverallTourismReduction::GetTypeName() {
    /* XP2 assembly
    0x23d3ef0: lea    rax,[rip+0xacf31c]        # 2ea3213 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdae3>
    0x23d3ef7: ret
    */
    throw "TODO: reconstruct 0x23d3ef0";
}
// XP2 pending 0x23d3f00
void c6::tourism::AdjustPlayerOverallTourismReduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3f00: ret
    */
    throw "TODO: reconstruct 0x23d3f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerReligiousTourismReduction
// XP2 pending 0x2432330
c6::tourism::AdjustPlayerReligiousTourismReduction::~AdjustPlayerReligiousTourismReduction() {
    /* XP2 assembly
    0x2432330: push   rbx
    0x2432331: mov    rbx,rdi
    0x2432334: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432339: mov    rdi,rbx
    0x243233c: pop    rbx
    0x243233d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432330";
}
// XP2 pending 0x249bf70
c6::tourism::AdjustPlayerReligiousTourismReduction::AdjustPlayerReligiousTourismReduction() {
    /* XP2 assembly
    0x249bf70: push   rbx
    0x249bf71: mov    rbx,rdi
    0x249bf74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249bf79: mov    rax,QWORD PTR [rip+0x1677940]        # 3b138c0 <vtable for GameEffects::Effects::AdjustPlayerReligiousTourismReduction+0xd4128>
    0x249bf80: add    rax,0x10
    0x249bf84: mov    QWORD PTR [rbx],rax
    0x249bf87: pop    rbx
    0x249bf88: ret
    */
    throw "TODO: reconstruct 0x249bf70";
}
// XP2 pending 0x234ff70
const char * c6::tourism::AdjustPlayerReligiousTourismReduction::GetTypeName() {
    /* XP2 assembly
    0x234ff70: lea    rax,[rip+0xb483a6]        # 2e9831d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2bed>
    0x234ff77: ret
    */
    throw "TODO: reconstruct 0x234ff70";
}
// XP2 pending 0x234ff80
void c6::tourism::AdjustPlayerReligiousTourismReduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ff80: ret
    */
    throw "TODO: reconstruct 0x234ff80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTourism
// XP2 pending 0x2432450
c6::tourism::AdjustPlayerTourism::~AdjustPlayerTourism() {
    /* XP2 assembly
    0x2432450: push   rbx
    0x2432451: mov    rbx,rdi
    0x2432454: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432459: mov    rdi,rbx
    0x243245c: pop    rbx
    0x243245d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432450";
}
// XP2 pending 0x249e580
c6::tourism::AdjustPlayerTourism::AdjustPlayerTourism() {
    /* XP2 assembly
    0x249e580: push   rbx
    0x249e581: mov    rbx,rdi
    0x249e584: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249e589: mov    rax,QWORD PTR [rip+0x1674248]        # 3b127d8 <vtable for GameEffects::Effects::AdjustPlayerTourism+0xd2bf0>
    0x249e590: add    rax,0x10
    0x249e594: mov    QWORD PTR [rbx],rax
    0x249e597: pop    rbx
    0x249e598: ret
    */
    throw "TODO: reconstruct 0x249e580";
}
// XP2 pending 0x2350cf0
const char * c6::tourism::AdjustPlayerTourism::GetTypeName() {
    /* XP2 assembly
    0x2350cf0: lea    rax,[rip+0xac1ffd]        # 2e12cf4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1244>
    0x2350cf7: ret
    */
    throw "TODO: reconstruct 0x2350cf0";
}
// XP2 pending 0x2350d00
void c6::tourism::AdjustPlayerTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350d00: push   rax
    0x2350d01: lea    rsi,[rip+0xb47eae]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2350d08: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2350d0d: lea    rsi,[rip+0xc2f7d8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x2350d14: mov    rdi,rax
    0x2350d17: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2350d1c: mov    rdi,rax
    0x2350d1f: pop    rax
    0x2350d20: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x2350d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTourismFromNationalParks
// XP2 pending 0x2436350
c6::tourism::AdjustPlayerTourismFromNationalParks::~AdjustPlayerTourismFromNationalParks() {
    /* XP2 assembly
    0x2436350: push   rbx
    0x2436351: mov    rbx,rdi
    0x2436354: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436359: mov    rdi,rbx
    0x243635c: pop    rbx
    0x243635d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436350";
}
// XP2 pending 0x2590190
c6::tourism::AdjustPlayerTourismFromNationalParks::AdjustPlayerTourismFromNationalParks() {
    /* XP2 assembly
    0x2590190: push   rbx
    0x2590191: mov    rbx,rdi
    0x2590194: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2590199: mov    rax,QWORD PTR [rip+0x158e7c0]        # 3b1e960 <vtable for GameEffects::Effects::AdjustPlayerTourismFromNationalParks+0xcb688>
    0x25901a0: add    rax,0x10
    0x25901a4: mov    QWORD PTR [rbx],rax
    0x25901a7: pop    rbx
    0x25901a8: ret
    */
    throw "TODO: reconstruct 0x2590190";
}
// XP2 pending 0x23a7f00
const char * c6::tourism::AdjustPlayerTourismFromNationalParks::GetTypeName() {
    /* XP2 assembly
    0x23a7f00: lea    rax,[rip+0xaf6d71]        # 2e9ec78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9548>
    0x23a7f07: ret
    */
    throw "TODO: reconstruct 0x23a7f00";
}
// XP2 pending 0x23a7f10
void c6::tourism::AdjustPlayerTourismFromNationalParks::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7f10: push   rax
    0x23a7f11: lea    rsi,[rip+0xaf0c9e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a7f18: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7f1d: lea    rsi,[rip+0xbd85c8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a7f24: mov    rdi,rax
    0x23a7f27: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7f2c: mov    rdi,rax
    0x23a7f2f: pop    rax
    0x23a7f30: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23a7f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier
// XP2 pending 0x24324f0
c6::tourism::AdjustPlayerTradeRouteTourismModifier::~AdjustPlayerTradeRouteTourismModifier() {
    /* XP2 assembly
    0x24324f0: push   rbx
    0x24324f1: mov    rbx,rdi
    0x24324f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24324f9: mov    rdi,rbx
    0x24324fc: pop    rbx
    0x24324fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24324f0";
}
// XP2 pending 0x24a0160
c6::tourism::AdjustPlayerTradeRouteTourismModifier::AdjustPlayerTradeRouteTourismModifier() {
    /* XP2 assembly
    0x24a0160: push   rbx
    0x24a0161: mov    rbx,rdi
    0x24a0164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a0169: mov    rax,QWORD PTR [rip+0x167cc28]        # 3b1cd98 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier+0xdce90>
    0x24a0170: add    rax,0x10
    0x24a0174: mov    QWORD PTR [rbx],rax
    0x24a0177: pop    rbx
    0x24a0178: ret
    */
    throw "TODO: reconstruct 0x24a0160";
}
// XP2 pending 0x23513f0
const char * c6::tourism::AdjustPlayerTradeRouteTourismModifier::GetTypeName() {
    /* XP2 assembly
    0x23513f0: lea    rax,[rip+0xac184c]        # 2e12c43 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1193>
    0x23513f7: ret
    */
    throw "TODO: reconstruct 0x23513f0";
}
// XP2 pending 0x2351400
void c6::tourism::AdjustPlayerTradeRouteTourismModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351400: ret
    */
    throw "TODO: reconstruct 0x2351400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerGreatWorkInCity
// XP2 pending 0x2434ab0
c6::tourism::GrantYieldPerGreatWorkInCity::~GrantYieldPerGreatWorkInCity() {
    /* XP2 assembly
    0x2434ab0: push   rbx
    0x2434ab1: mov    rbx,rdi
    0x2434ab4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434ab9: mov    rdi,rbx
    0x2434abc: pop    rbx
    0x2434abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434ab0";
}
// XP2 pending 0x24f3b20
c6::tourism::GrantYieldPerGreatWorkInCity::GrantYieldPerGreatWorkInCity() {
    /* XP2 assembly
    0x24f3b20: push   rbx
    0x24f3b21: mov    rbx,rdi
    0x24f3b24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f3b29: mov    rax,QWORD PTR [rip+0x1628030]        # 3b1bb60 <vtable for GameEffects::Effects::GrantYieldPerGreatWorkInCity+0xd1fb8>
    0x24f3b30: add    rax,0x10
    0x24f3b34: mov    QWORD PTR [rbx],rax
    0x24f3b37: pop    rbx
    0x24f3b38: ret
    */
    throw "TODO: reconstruct 0x24f3b20";
}
// XP2 pending 0x236f2e0
const char * c6::tourism::GrantYieldPerGreatWorkInCity::GetTypeName() {
    /* XP2 assembly
    0x236f2e0: lea    rax,[rip+0xb2c16d]        # 2e9b454 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d24>
    0x236f2e7: ret
    */
    throw "TODO: reconstruct 0x236f2e0";
}
// XP2 pending 0x236f2f0
void c6::tourism::GrantYieldPerGreatWorkInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236f2f0: ret
    */
    throw "TODO: reconstruct 0x236f2f0";
}
#endif // XP2 scaffold
