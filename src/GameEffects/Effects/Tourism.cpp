#include "GameEffects/Effects/Tourism.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/City/Buildings/Relics.hpp"

namespace Simulation::Tourism {
namespace {
Int negate(Int amount) { return Int(0u - Hash(amount)); }
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cee40
std::string_view AdjustCityGreenEnergyTourism::GetTypeName() {
    return "EFFECT_ADJUST_CITY_GREEN_ENERGY_TOURISM";
}

// Linux XP2 RVA 0x23cee60
bool AdjustCityGreenEnergyTourism::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23ceee0
bool AdjustCityGreenEnergyTourism::Apply(GameCore::City::Instance& city) {
    city.EditCulture().ChangeTourismFromGreenEnergyModifier(amount_);
    return true;
}

// Linux XP2 RVA 0x23cef00
bool AdjustCityGreenEnergyTourism::Remove(GameCore::City::Instance& city) {
    city.EditCulture().ChangeTourismFromGreenEnergyModifier(Simulation::Tourism::negate(amount_));
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::Tourism {

std::optional<Modifiers::EffectFactory> TourismEffectFactory(
        Hash type, std::string_view name, std::span<const GameEffects::ArgumentFunction> functions) {
    if (name != GameEffects::Effects::AdjustCityGreenEnergyTourism::GetTypeName()) return {};
    return Modifiers::MakeEffectFactory(type, [functions] {
        auto effect = std::make_shared<GameEffects::Effects::AdjustCityGreenEnergyTourism>();
        effect->functions = functions;
        return effect;
    });
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234abf0
bool AdjustDistrictTourismAdjacencyYieldModifier::Initialize(
        const GameEffects::ArgumentProcessor& args, std::span<const std::string> yields) {
    amount = args.GetNumericValue("Amount", 0) >> 8;
    yield = args.GetYieldIndex("YieldType", yields, -1);
    return true;
}

// Linux XP2 RVA 0x234acb0
bool AdjustDistrictTourismAdjacencyYieldModifier::Apply(Simulation::Tourism::District& district) const {
    district.ChangeTourismAdjacencyYieldModifier(yield, amount);
    return true;
}

// Linux XP2 RVA 0x234acd0
bool AdjustDistrictTourismAdjacencyYieldModifier::Remove(Simulation::Tourism::District& district) const {
    district.ChangeTourismAdjacencyYieldModifier(yield, Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23469a0
bool AdjustCityGreatWorkYield::Initialize(const Simulation::Tourism::Arguments& args) {
    change = args.change_q8 >> 8;
    scaling = args.scaling_q8 >> 8;
    object = args.object;
    yield = args.yield;
    if (change != 0) scaling = 0;
    return true;
}

// Linux XP2 RVA 0x2346b50
bool AdjustCityGreatWorkYield::Apply(GameCore::City::Culture& city) const {
    city.ChangeGreatWorkYieldModifier(object, yield, change, scaling);
    return true;
}

// Linux XP2 RVA 0x2346b80
bool AdjustCityGreatWorkYield::Remove(GameCore::City::Culture& city) const {
    city.ChangeGreatWorkYieldModifier(object, yield, Simulation::Tourism::negate(change), Simulation::Tourism::negate(scaling));
    return true;
}

// Linux XP2 RVA 0x2347f30
bool AdjustCityTourismLateEras::Initialize(const Simulation::Tourism::Arguments& args) {
    modifier = args.modifier_q8 >> 8;
    era = args.era;
    return true;
}

// Linux XP2 RVA 0x2347ff0
bool AdjustCityTourismLateEras::Apply(GameCore::City::Culture& city) const {
    city.SetMinEraEnhancedTourismModifier(era, modifier);
    return true;
}

// Linux XP2 RVA 0x2348010
bool AdjustCityTourismLateEras::Remove(GameCore::City::Culture& city) const {
    city.SetMinEraEnhancedTourismModifier(-1, 0);
    return true;
}

// Linux XP2 RVA 0x23a3c30
bool AdjustCityTourism::Initialize(const Simulation::Tourism::Arguments& args) {
    scaling = args.scaling_q8 >> 8;
    wonders = args.boosts_wonders;
    religious = args.religious;
    improvement = args.improvement;
    object = args.object;
    return true;
}

// Linux XP2 RVA 0x23a3dc0
bool AdjustCityTourism::Apply(Simulation::Tourism::City& city, Simulation::Tourism::Int source) const {
    city.ChangeTourism(improvement, object, wonders, religious, scaling, source);
    return true;
}

// Linux XP2 RVA 0x23a3e00
bool AdjustCityTourism::Remove(Simulation::Tourism::City& city, Simulation::Tourism::Int source) const {
    city.ChangeTourism(improvement, object, wonders, religious, Simulation::Tourism::negate(scaling), source);
    return true;
}

// Linux XP2 RVA 0x23a3e40
bool AdjustCityTourism::Apply(const Simulation::Modifiers::Object& subject, Simulation::Tourism::Int source) const {
    const auto* object = dynamic_cast<Simulation::Tourism::CityObject*>(subject.get());
    if (!object || !object->city) return false;
    Apply(*object->city, source);
    return true;
}

// Linux XP2 RVA 0x23a3e80
bool AdjustCityTourism::Remove(const Simulation::Modifiers::Object& subject, Simulation::Tourism::Int source) const {
    const auto* object = dynamic_cast<Simulation::Tourism::CityObject*>(subject.get());
    if (!object || !object->city) return false;
    Remove(*object->city, source);
    return true;
}

Simulation::Modifiers::Effect AdjustCityTourism::Bind() const {
    Simulation::Modifiers::Effect result;
    result.apply = [rule = *this](const auto& object, Simulation::Tourism::Int source) { return rule.Apply(object, source); };
    result.remove = [rule = *this](const auto& object, Simulation::Tourism::Int source) { return rule.Remove(object, source); };
    return result;
}

// Linux XP2 RVA 0x234b6e0
bool AdjustExtraGreatWorkSlots::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    slot = args.slot;
    building = args.building;
    return true;
}

// Linux XP2 RVA 0x234b820
bool AdjustExtraGreatWorkSlots::Apply(Simulation::Relics::Buildings& buildings, const Simulation::PlayerBuildingProduction& player,
                                      const Simulation::Relics::Rules& rules) const {
    buildings.ChangeExtraGreatWorkSlots(player.GetBuildBuilding(building), slot, amount, rules);
    return true;
}

// Linux XP2 RVA 0x234b870
bool AdjustExtraGreatWorkSlots::Remove(Simulation::Relics::Buildings&) const { return false; }

// Linux XP2 RVA 0x234b880
bool AdjustExtraGreatWorkSlots::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236f300
bool GrantYieldPerGreatWorkInCity::Initialize(const Simulation::Tourism::Arguments& args) {
    object = args.object;
    yield = args.yield;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236f430
bool GrantYieldPerGreatWorkInCity::Apply(const Simulation::Tourism::City& city, const Simulation::PlotYield::YieldTypes& indices) const {
    const auto count = city.buildings && city.rules.great_works
        ? city.buildings->GetNumGreatWorks(*city.rules.great_works, object) : 0;
    const Simulation::Tourism::Int total_q8 = Simulation::Tourism::Int((Simulation::Tourism::Hash(amount) * Simulation::Tourism::Hash(count)) << 8);
    city.rules.world.grants.GrantYield(city.record.GetOwner(), yield, total_q8, indices);
    return false;
}

// Linux XP2 RVA 0x236f4a0
bool GrantYieldPerGreatWorkInCity::Remove(const Simulation::Tourism::City&) const { return false; }

// Linux XP2 RVA 0x236f4b0
bool GrantYieldPerGreatWorkInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234e190
bool AdjustPlayerAutoThemedBuilding::Initialize(const Simulation::Tourism::Arguments& args) {
    building = args.building;
    return true;
}

// Linux XP2 RVA 0x234e210
bool AdjustPlayerAutoThemedBuilding::Apply(GameCore::Player::Culture& player, const Simulation::PlayerBuildingProduction& production) {
    building = production.GetBuildBuilding(building);
    if (building != -1) player.SetAutoThemedBuilding(building);
    return true;
}

// Linux XP2 RVA 0x234e260
bool AdjustPlayerAutoThemedBuilding::Remove(GameCore::Player::Culture& player) const {
    player.SetAutoThemedBuilding(-1);
    return true;
}

// Linux XP2 RVA 0x23cdd00
bool AdjustAutoThemedBuildingsWithXSlots::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    wonder = args.is_wonder;
    return true;
}

// Linux XP2 RVA 0x23cddb0
bool AdjustAutoThemedBuildingsWithXSlots::Apply(GameCore::Player::Culture& player) const {
    if (wonder) player.ChangeAutoThemedWondersWithXSlots(amount);
    else player.ChangeAutoThemedBuildingsWithXSlots(amount);
    return true;
}

// Linux XP2 RVA 0x23cddf0
bool AdjustAutoThemedBuildingsWithXSlots::Remove(GameCore::Player::Culture& player) const {
    if (wonder) player.ChangeAutoThemedWondersWithXSlots(Simulation::Tourism::negate(amount));
    else player.ChangeAutoThemedBuildingsWithXSlots(Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d12c0
bool AdjustGreatWorkObjectNoTourism::Initialize(const Simulation::Tourism::Arguments& args) {
    object = args.object;
    disabled = args.no_tourism;
    return true;
}

// Linux XP2 RVA 0x23d1360
bool AdjustGreatWorkObjectNoTourism::Apply(GameCore::Player::Culture& player) const {
    player.SetGreatWorkObjectNoTourism(object, disabled);
    return true;
}

// Linux XP2 RVA 0x23d1380
bool AdjustGreatWorkObjectNoTourism::Remove(GameCore::Player::Culture& player) const {
    player.SetGreatWorkObjectNoTourism(object, !disabled);
    return true;
}

// Linux XP2 RVA 0x23d13d0
bool AdjustGreatWorkObjectTourismModifier::Initialize(const Simulation::Tourism::Arguments& args) {
    object = args.object;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d1490
bool AdjustGreatWorkObjectTourismModifier::Apply(GameCore::Player::Culture& player) const {
    player.ChangeGreatWorkObjectTourismModifier(object, amount);
    return true;
}

// Linux XP2 RVA 0x23d14b0
bool AdjustGreatWorkObjectTourismModifier::Remove(GameCore::Player::Culture& player) const {
    player.ChangeGreatWorkObjectTourismModifier(object, Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234e0c0
bool AdjustPlayerAlwaysFullReligiousTourism::Initialize(const Simulation::Tourism::Arguments& args) {
    enable = args.enable;
    return true;
}

// Linux XP2 RVA 0x234e120
bool AdjustPlayerAlwaysFullReligiousTourism::Apply(GameCore::Player::Culture& player) const {
    player.SetAlwaysFullReligiousTourism(enable);
    return true;
}

// Linux XP2 RVA 0x234e140
bool AdjustPlayerAlwaysFullReligiousTourism::Remove(GameCore::Player::Culture& player) const {
    player.SetAlwaysFullReligiousTourism(!enable);
    return true;
}

// Linux XP2 RVA 0x23a7f40
bool AdjustPlayerTourismFromNationalParks::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7fc0
bool AdjustPlayerTourismFromNationalParks::Apply(GameCore::Game::NationalParks& parks, Simulation::Tourism::Int player) const {
    parks.ChangeTourismNationalParksModifier(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a7fe0
bool AdjustPlayerTourismFromNationalParks::Remove(GameCore::Game::NationalParks& parks, Simulation::Tourism::Int player) const {
    parks.ChangeTourismNationalParksModifier(player, Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234ad10
bool AdjustDistrictTourismChange::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234ad90
bool AdjustDistrictTourismChange::Apply(Simulation::Tourism::District& subject) const {
    subject.ChangeTourismChange(amount);
    return true;
}

// Linux XP2 RVA 0x234adb0
bool AdjustDistrictTourismChange::Remove(Simulation::Tourism::District& subject) const {
    subject.ChangeTourismChange(Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cef40
bool AdjustCityImprovementTourism::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cefc0
bool AdjustCityImprovementTourism::Apply(Simulation::Tourism::City& subject) const {
    subject.ChangeImprovementTourismModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cefe0
bool AdjustCityImprovementTourism::Remove(Simulation::Tourism::City& subject) const {
    subject.ChangeImprovementTourismModifier(Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cf020
bool AdjustCityNationalParkTourism::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf0a0
bool AdjustCityNationalParkTourism::Apply(Simulation::Tourism::City& subject) const {
    subject.ChangeNationalParkTourismModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cf0c0
bool AdjustCityNationalParkTourism::Remove(Simulation::Tourism::City& subject) const {
    subject.ChangeNationalParkTourismModifier(Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cf510
bool AdjustCityTourismPerFeature::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf590
bool AdjustCityTourismPerFeature::Apply(Simulation::Tourism::City& subject) const {
    subject.ChangeTourismPerFeature(amount);
    return true;
}

// Linux XP2 RVA 0x23cf5b0
bool AdjustCityTourismPerFeature::Remove(Simulation::Tourism::City& subject) const {
    subject.ChangeTourismPerFeature(Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cd2f0
bool AdjustAllGreatWorksTourismModifier::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd370
bool AdjustAllGreatWorksTourismModifier::Apply(GameCore::Player::Culture& subject) const {
    subject.ChangeAllGreatWorksTourismReplacement(amount);
    return true;
}

// Linux XP2 RVA 0x23cd390
bool AdjustAllGreatWorksTourismModifier::Remove(GameCore::Player::Culture& subject) const {
    subject.ChangeAllGreatWorksTourismReplacement(Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cd3d0
bool AdjustAllGreatWorksYieldsModifier::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd450
bool AdjustAllGreatWorksYieldsModifier::Apply(GameCore::Player::Culture& subject) const {
    subject.ChangeAllGreatWorksYieldReplacement(amount);
    return true;
}

// Linux XP2 RVA 0x23cd470
bool AdjustAllGreatWorksYieldsModifier::Remove(GameCore::Player::Culture& subject) const {
    subject.ChangeAllGreatWorksYieldReplacement(Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234ff90
bool AdjustPlayerReligiousTourismReduction::Initialize(const Simulation::Tourism::Arguments& args) {
    modifier = args.modifier_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2350010
bool AdjustPlayerReligiousTourismReduction::Apply(GameCore::Player::Culture& subject) const {
    subject.ChangeReligiousTourismReduction(modifier);
    return true;
}

// Linux XP2 RVA 0x2350030
bool AdjustPlayerReligiousTourismReduction::Remove(GameCore::Player::Culture& subject) const {
    subject.ChangeReligiousTourismReduction(Simulation::Tourism::negate(modifier));
    return true;
}

// Linux XP2 RVA 0x2350d30
bool AdjustPlayerTourism::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2350db0
bool AdjustPlayerTourism::Apply(GameCore::Player::Culture& subject) const {
    subject.ChangeTourismModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2350dd0
bool AdjustPlayerTourism::Remove(GameCore::Player::Culture& subject) const {
    subject.ChangeTourismModifier(Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2351410
bool AdjustPlayerTradeRouteTourismModifier::Initialize(const Simulation::Tourism::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2351490
bool AdjustPlayerTradeRouteTourismModifier::Apply(GameCore::Player::Culture& subject) const {
    subject.ChangeExtraTradeRouteTourismModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23514b0
bool AdjustPlayerTradeRouteTourismModifier::Remove(GameCore::Player::Culture& subject) const {
    subject.ChangeExtraTradeRouteTourismModifier(Simulation::Tourism::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d3f10
bool AdjustPlayerOverallTourismReduction::Initialize(const Simulation::Tourism::Arguments& args) {
    modifier = args.modifier_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d3f90
bool AdjustPlayerOverallTourismReduction::Apply(GameCore::Player::Culture& subject) const {
    subject.ChangeOverallTourismReduction(modifier);
    return true;
}

// Linux XP2 RVA 0x23d3fb0
bool AdjustPlayerOverallTourismReduction::Remove(GameCore::Player::Culture& subject) const {
    subject.ChangeOverallTourismReduction(Simulation::Tourism::negate(modifier));
    return true;
}

// Linux XP2 RVA 0x23cd2d0
const char* AdjustAllGreatWorksTourismModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_GREAT_WORKS_TOURISM_MODIFIER"; }

// Linux XP2 RVA 0x23cd2e0
void AdjustAllGreatWorksTourismModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e43e0
void AdjustAllGreatWorksTourismModifier::Construct() {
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
    ::xp2::unimplemented(0x25e43e0);
}

// Linux XP2 RVA 0x23cd3b0
const char* AdjustAllGreatWorksYieldsModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_GREAT_WORKS_YIELDS_MODIFIER"; }

// Linux XP2 RVA 0x23cd3c0
void AdjustAllGreatWorksYieldsModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e4940
void AdjustAllGreatWorksYieldsModifier::Construct() {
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
    ::xp2::unimplemented(0x25e4940);
}

// Linux XP2 RVA 0x23cdce0
const char* AdjustAutoThemedBuildingsWithXSlots::GetTypeName() { return "EFFECT_ADJUST_AUTO_THEMED_BUILDINGS_WITH_X_SLOTS"; }

// Linux XP2 RVA 0x23cdcf0
void AdjustAutoThemedBuildingsWithXSlots::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e6450
void AdjustAutoThemedBuildingsWithXSlots::Construct() {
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
    ::xp2::unimplemented(0x25e6450);
}

// Linux XP2 RVA 0x2346980
const char* AdjustCityGreatWorkYield::GetTypeName() { return "EFFECT_ADJUST_CITY_GREATWORK_YIELD"; }

// Linux XP2 RVA 0x2346990
void AdjustCityGreatWorkYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2473250
void AdjustCityGreatWorkYield::Construct() {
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
    ::xp2::unimplemented(0x2473250);
}

// Linux XP2 RVA 0x23cee50
void AdjustCityGreenEnergyTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25eb500
void AdjustCityGreenEnergyTourism::Construct() {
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
    ::xp2::unimplemented(0x25eb500);
}

// Linux XP2 RVA 0x23cef20
const char* AdjustCityImprovementTourism::GetTypeName() { return "EFFECT_ADJUST_CITY_IMPROVEMENT_TOURISM"; }

// Linux XP2 RVA 0x23cef30
void AdjustCityImprovementTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25eba60
void AdjustCityImprovementTourism::Construct() {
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
    ::xp2::unimplemented(0x25eba60);
}

// Linux XP2 RVA 0x23cf000
const char* AdjustCityNationalParkTourism::GetTypeName() { return "EFFECT_ADJUST_CITY_NATIONAL_PARK_TOURISM"; }

// Linux XP2 RVA 0x23cf010
void AdjustCityNationalParkTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ebfc0
void AdjustCityNationalParkTourism::Construct() {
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
    ::xp2::unimplemented(0x25ebfc0);
}

// Linux XP2 RVA 0x23a3c10
const char* AdjustCityTourism::GetTypeName() { return "EFFECT_ADJUST_CITY_TOURISM"; }

// Linux XP2 RVA 0x23a3c20
void AdjustCityTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257edd0
void AdjustCityTourism::Construct() {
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
    ::xp2::unimplemented(0x257edd0);
}

// Linux XP2 RVA 0x2347f10
const char* AdjustCityTourismLateEras::GetTypeName() { return "EFFECT_ADJUST_CITY_TOURISM_LATE_ERAS"; }

// Linux XP2 RVA 0x2347f20
void AdjustCityTourismLateEras::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2479a10
void AdjustCityTourismLateEras::Construct() {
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
    ::xp2::unimplemented(0x2479a10);
}

// Linux XP2 RVA 0x23cf4f0
const char* AdjustCityTourismPerFeature::GetTypeName() { return "EFFECT_ADJUST_CITY_TOURISM_PER_FEATURE"; }

// Linux XP2 RVA 0x23cf500
void AdjustCityTourismPerFeature::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25edfc0
void AdjustCityTourismPerFeature::Construct() {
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
    ::xp2::unimplemented(0x25edfc0);
}

// Linux XP2 RVA 0x234abd0
const char* AdjustDistrictTourismAdjacencyYieldModifier::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_TOURISM_ADJACENCY_YIELD_MOFIFIER"; }

// Linux XP2 RVA 0x234abe0
void AdjustDistrictTourismAdjacencyYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2484410
void AdjustDistrictTourismAdjacencyYieldModifier::Construct() {
    /* XP2 assembly
    0x2484410: push   rbx
    0x2484411: mov    rbx,rdi
    0x2484414: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2484419: mov    rax,QWORD PTR [rip+0x168fc08]        # 3b14028 <vtable for GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier+0xd7440>
    0x2484420: add    rax,0x10
    0x2484424: mov    QWORD PTR [rbx],rax
    0x2484427: pop    rbx
    0x2484428: ret
    */
    ::xp2::unimplemented(0x2484410);
}

// Linux XP2 RVA 0x234acf0
const char* AdjustDistrictTourismChange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_TOURISM_CHANGE"; }

// Linux XP2 RVA 0x234ad00
void AdjustDistrictTourismChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2484970
void AdjustDistrictTourismChange::Construct() {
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
    ::xp2::unimplemented(0x2484970);
}

// Linux XP2 RVA 0x234b6c0
const char* AdjustExtraGreatWorkSlots::GetTypeName() { return "EFFECT_ADJUST_EXTRA_GREAT_WORK_SLOTS"; }

// Linux XP2 RVA 0x234b6d0
void AdjustExtraGreatWorkSlots::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2487f30
void AdjustExtraGreatWorkSlots::Construct() {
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
    ::xp2::unimplemented(0x2487f30);
}

// Linux XP2 RVA 0x23d12a0
const char* AdjustGreatWorkObjectNoTourism::GetTypeName() { return "EFFECT_ADJUST_GREAT_WORK_OBJECT_NO_TOURISM"; }

// Linux XP2 RVA 0x23d12b0
void AdjustGreatWorkObjectNoTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f5310
void AdjustGreatWorkObjectNoTourism::Construct() {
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
    ::xp2::unimplemented(0x25f5310);
}

// Linux XP2 RVA 0x23d13b0
const char* AdjustGreatWorkObjectTourismModifier::GetTypeName() { return "EFFECT_ADJUST_GREAT_WORK_OBJECT_TOURISM_MODIFIER"; }

// Linux XP2 RVA 0x23d13c0
void AdjustGreatWorkObjectTourismModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f5870
void AdjustGreatWorkObjectTourismModifier::Construct() {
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
    ::xp2::unimplemented(0x25f5870);
}

// Linux XP2 RVA 0x234e0a0
const char* AdjustPlayerAlwaysFullReligiousTourism::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_FULL_RELIGIOUS_TOURISM"; }

// Linux XP2 RVA 0x234e0b0
void AdjustPlayerAlwaysFullReligiousTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2492c00
void AdjustPlayerAlwaysFullReligiousTourism::Construct() {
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
    ::xp2::unimplemented(0x2492c00);
}

// Linux XP2 RVA 0x234e170
const char* AdjustPlayerAutoThemedBuilding::GetTypeName() { return "EFFECT_ADJUST_PLAYER_AUTO_THEMED_BUILDING"; }

// Linux XP2 RVA 0x234e180
void AdjustPlayerAutoThemedBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2493160
void AdjustPlayerAutoThemedBuilding::Construct() {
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
    ::xp2::unimplemented(0x2493160);
}

// Linux XP2 RVA 0x23d3ef0
const char* AdjustPlayerOverallTourismReduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OVERALL_TOURISM_REDUCTION"; }

// Linux XP2 RVA 0x23d3f00
void AdjustPlayerOverallTourismReduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26015b0
void AdjustPlayerOverallTourismReduction::Construct() {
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
    ::xp2::unimplemented(0x26015b0);
}

// Linux XP2 RVA 0x234ff70
const char* AdjustPlayerReligiousTourismReduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RELIGIOUS_TOURISM_REDUCTION"; }

// Linux XP2 RVA 0x234ff80
void AdjustPlayerReligiousTourismReduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249bf70
void AdjustPlayerReligiousTourismReduction::Construct() {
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
    ::xp2::unimplemented(0x249bf70);
}

// Linux XP2 RVA 0x2350cf0
const char* AdjustPlayerTourism::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOURISM"; }

// Linux XP2 RVA 0x2350d00
void AdjustPlayerTourism::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x249e580
void AdjustPlayerTourism::Construct() {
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
    ::xp2::unimplemented(0x249e580);
}

// Linux XP2 RVA 0x23a7f00
const char* AdjustPlayerTourismFromNationalParks::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOURISM_FROM_NATIONAL_PARKS"; }

// Linux XP2 RVA 0x23a7f10
void AdjustPlayerTourismFromNationalParks::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x2590190
void AdjustPlayerTourismFromNationalParks::Construct() {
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
    ::xp2::unimplemented(0x2590190);
}

// Linux XP2 RVA 0x23513f0
const char* AdjustPlayerTradeRouteTourismModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_TOURISM_MODIFIER"; }

// Linux XP2 RVA 0x2351400
void AdjustPlayerTradeRouteTourismModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a0160
void AdjustPlayerTradeRouteTourismModifier::Construct() {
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
    ::xp2::unimplemented(0x24a0160);
}

// Linux XP2 RVA 0x236f2e0
const char* GrantYieldPerGreatWorkInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_GREAT_WORK_IN_CITY"; }

// Linux XP2 RVA 0x236f2f0
void GrantYieldPerGreatWorkInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f3b20
void GrantYieldPerGreatWorkInCity::Construct() {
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
    ::xp2::unimplemented(0x24f3b20);
}

} // namespace GameEffects::Effects
