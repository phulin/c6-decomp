#include "GameEffects/Effects/ReligiousActions.hpp"

#include "GameEffects/ArgumentProcessor.hpp"

namespace Simulation::ReligiousActions {
namespace {

Id negate(Id value) { return Id(0u - Hash(value)); }

GameCore::Game::ReligionData* subject(GameCore::Game::Religion& game, Id type) {
    return type == -1 || type == 0 ? nullptr : game.EditReligion(type);
}

} // namespace
} // namespace Simulation::ReligiousActions

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd9c0
bool AdjustAnyoneCondemnsFavor::Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8, Simulation::ReligiousActions::Id religion) {
    amount = amount_q8.value_or(256) >> 8;
    type = religion;
    return true;
}

// Linux XP2 RVA 0x23cda80
bool AdjustAnyoneCondemnsFavor::Apply(GameCore::Game::Religion& game) const {
    auto* data = Simulation::ReligiousActions::subject(game, type);
    if (!data) return false;
    data->ChangeAnyoneCondemnsFavor(amount);
    return true;
}

// Linux XP2 RVA 0x23cdac0
bool AdjustAnyoneCondemnsFavor::Remove(GameCore::Game::Religion& game) const {
    auto* data = Simulation::ReligiousActions::subject(game, type);
    if (!data) return false;
    data->ChangeAnyoneCondemnsFavor(Simulation::ReligiousActions::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cfaa0
bool AdjustCondemnProhibited::Initialize(std::optional<Simulation::ReligiousActions::Id> prohibited_q8, Simulation::ReligiousActions::Id religion) {
    prohibited = (prohibited_q8.value_or(256) >> 8) != 0;
    type = religion;
    return true;
}

// Linux XP2 RVA 0x23cfb60
bool AdjustCondemnProhibited::Apply(GameCore::Game::Religion& game) const {
    auto* data = Simulation::ReligiousActions::subject(game, type);
    if (!data) return false;
    data->SetCondemnProhibited(prohibited);
    return true;
}

// Linux XP2 RVA 0x23cfba0
bool AdjustCondemnProhibited::Remove(GameCore::Game::Religion& game) const {
    auto* data = Simulation::ReligiousActions::subject(game, type);
    if (!data) return false;
    data->SetCondemnProhibited(!prohibited);
    return true;
}

// Linux XP2 RVA 0x23539a0
bool AdjustReligiousCombatLoss::Initialize(std::optional<Simulation::ReligiousActions::Id> reduction_q8) {
    reduction = reduction_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2353a20
bool AdjustReligiousCombatLoss::Apply(GameCore::Player::Religion& founder) const {
    founder.ChangeCombatLoss(Simulation::ReligiousActions::negate(reduction));
    return true;
}

// Linux XP2 RVA 0x2353a60
bool AdjustReligiousCombatLoss::Remove(GameCore::Player::Religion& founder) const {
    founder.ChangeCombatLoss(reduction);
    return true;
}

// Linux XP2 RVA 0x2353aa0
bool AdjustReligiousCombatLoss::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a3800
bool AdjustCityReligiousCombatBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a3880
bool AdjustCityReligiousCombatBonus::Apply(CityReference city) {
    city->EditReligion().ChangeReligiousCombatBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a38a0
bool AdjustCityReligiousCombatBonus::Remove(CityReference city) {
    city->EditReligion().ChangeReligiousCombatBonus(Simulation::ReligiousActions::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d8760
bool AdjustUnitsReligiousStrengthByRelionType::Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8, Simulation::ReligiousActions::Id religion_index) {
    amount = amount_q8.value_or(0) >> 8;
    index = religion_index;
    return true;
}

// Both native effects return zero after changing the indexed strength.
// Linux XP2 RVA 0x23d8820
bool AdjustUnitsReligiousStrengthByRelionType::Apply(GameCore::Player::Religion& player) const {
    player.ChangeUnitsReligionStrengthByReligion(index, amount);
    return false;
}

// Linux XP2 RVA 0x23d8840
bool AdjustUnitsReligiousStrengthByRelionType::Remove(GameCore::Player::Religion& player) const {
    player.ChangeUnitsReligionStrengthByReligion(index, Simulation::ReligiousActions::negate(amount));
    return false;
}

// Linux XP2 RVA 0x23a3580
bool AdjustCityReligionIgnoreCombat::Initialize(std::optional<bool> enabled) {
    enable = enabled.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a35e0
bool AdjustCityReligionIgnoreCombat::Apply(GameCore::City::Religion& city) const {
    city.SetReligionIgnoreCombat(enable);
    return true;
}

// Linux XP2 RVA 0x23a3600
bool AdjustCityReligionIgnoreCombat::Remove(GameCore::City::Religion& city) const {
    city.SetReligionIgnoreCombat(!enable);
    return true;
}

// Linux XP2 RVA 0x23a9370
bool AdjustUnitDirectLoyaltyDamage::Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a93f0
bool AdjustUnitDirectLoyaltyDamage::Apply(Simulation::Movement::Unit& unit, Simulation::ReligiousActions::Id maximum) const {
    unit.modifiers.ChangeDirectLoyaltyDamage(amount, maximum);
    return true;
}

// Linux XP2 RVA 0x23a9410
bool AdjustUnitDirectLoyaltyDamage::Remove(Simulation::Movement::Unit& unit, Simulation::ReligiousActions::Id maximum) const {
    unit.modifiers.ChangeDirectLoyaltyDamage(Simulation::ReligiousActions::negate(amount), maximum);
    return true;
}

// Linux XP2 RVA 0x23cd9a0
const char* AdjustAnyoneCondemnsFavor::GetTypeName() { return "EFFECT_ADJUST_RELIGION_ANYONE_CONDEMNS_FAVOR"; }

// Linux XP2 RVA 0x23cd9b0
void AdjustAnyoneCondemnsFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e5430
void AdjustAnyoneCondemnsFavor::Construct() {
    /* XP2 assembly
    0x25e5430: push   rbx
    0x25e5431: mov    rbx,rdi
    0x25e5434: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25e5439: mov    rax,QWORD PTR [rip+0x153b0d0]        # 3b20510 <vtable for GameEffects::Effects::AdjustAnyoneCondemnsFavor+0xc83d8>
    0x25e5440: add    rax,0x10
    0x25e5444: mov    QWORD PTR [rbx],rax
    0x25e5447: pop    rbx
    0x25e5448: ret
    */
    ::xp2::unimplemented(0x25e5430);
}

// Linux XP2 RVA 0x23a3560
const char* AdjustCityReligionIgnoreCombat::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_IGNORE_COMBAT"; }

// Linux XP2 RVA 0x23a3570
void AdjustCityReligionIgnoreCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257c2d0
void AdjustCityReligionIgnoreCombat::Construct() {
    /* XP2 assembly
    0x257c2d0: push   rbx
    0x257c2d1: mov    rbx,rdi
    0x257c2d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257c2d9: mov    rax,QWORD PTR [rip+0x15a27c8]        # 3b1eaa8 <vtable for GameEffects::Effects::AdjustCityReligionIgnoreCombat+0xcdcb0>
    0x257c2e0: add    rax,0x10
    0x257c2e4: mov    QWORD PTR [rbx],rax
    0x257c2e7: pop    rbx
    0x257c2e8: ret
    */
    ::xp2::unimplemented(0x257c2d0);
}

// Linux XP2 RVA 0x23a37e0
const char* AdjustCityReligiousCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGIOUS_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23a37f0
void AdjustCityReligiousCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cfa80
const char* AdjustCondemnProhibited::GetTypeName() { return "EFFECT_ADJUST_RELIGION_CONDEMN_PROHIBITED"; }

// Linux XP2 RVA 0x23cfa90
void AdjustCondemnProhibited::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25efaa0
void AdjustCondemnProhibited::Construct() {
    /* XP2 assembly
    0x25efaa0: push   rbx
    0x25efaa1: mov    rbx,rdi
    0x25efaa4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25efaa9: mov    rax,QWORD PTR [rip+0x152c458]        # 3b1bf08 <vtable for GameEffects::Effects::AdjustCondemnProhibited+0xc2a90>
    0x25efab0: add    rax,0x10
    0x25efab4: mov    QWORD PTR [rbx],rax
    0x25efab7: pop    rbx
    0x25efab8: ret
    */
    ::xp2::unimplemented(0x25efaa0);
}

// Linux XP2 RVA 0x2353980
const char* AdjustReligiousCombatLoss::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_COMBAT_LOSS"; }

// Linux XP2 RVA 0x2353990
void AdjustReligiousCombatLoss::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a99a0
void AdjustReligiousCombatLoss::Construct() {
    /* XP2 assembly
    0x24a99a0: push   rbx
    0x24a99a1: mov    rbx,rdi
    0x24a99a4: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24a99a9: mov    rax,QWORD PTR [rip+0x16638c0]        # 3b0d270 <vtable for GameEffects::Effects::AdjustReligiousCombatLoss+0xcc2a8>
    0x24a99b0: add    rax,0x10
    0x24a99b4: mov    QWORD PTR [rbx],rax
    0x24a99b7: pop    rbx
    0x24a99b8: ret
    */
    ::xp2::unimplemented(0x24a99a0);
}

// Linux XP2 RVA 0x23a9350
const char* AdjustUnitDirectLoyaltyDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIRECT_LOYALTY_DAMAGE"; }

// Linux XP2 RVA 0x23a9360
void AdjustUnitDirectLoyaltyDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2594880
void AdjustUnitDirectLoyaltyDamage::Construct() {
    /* XP2 assembly
    0x2594880: push   rbx
    0x2594881: mov    rbx,rdi
    0x2594884: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2594889: mov    rax,QWORD PTR [rip+0x157f4b0]        # 3b13d40 <vtable for GameEffects::Effects::AdjustUnitDirectLoyaltyDamage+0xc0238>
    0x2594890: add    rax,0x10
    0x2594894: mov    QWORD PTR [rbx],rax
    0x2594897: pop    rbx
    0x2594898: ret
    */
    ::xp2::unimplemented(0x2594880);
}

// Linux XP2 RVA 0x23d8740
const char* AdjustUnitsReligiousStrengthByRelionType::GetTypeName() { return "EFFECT_ADJUST_UNITS_RELIGIOUS_STRENGTH_BY_RELIGION_TYPE"; }

// Linux XP2 RVA 0x23d8750
void AdjustUnitsReligiousStrengthByRelionType::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2615900
void AdjustUnitsReligiousStrengthByRelionType::Construct() {
    /* XP2 assembly
    0x2615900: push   rbx
    0x2615901: mov    rbx,rdi
    0x2615904: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2615909: mov    rax,QWORD PTR [rip+0x1501858]        # 3b17168 <vtable for GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType+0xb96f0>
    0x2615910: add    rax,0x10
    0x2615914: mov    QWORD PTR [rbx],rax
    0x2615917: pop    rbx
    0x2615918: ret
    */
    ::xp2::unimplemented(0x2615900);
}

// Linux XP2 RVA 0x23a5520
bool AdjustInquisitionStartCharges::Initialize(std::optional<Simulation::Religion::Q8> amount_q8) {
    amount = amount_q8.value_or(-256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a55b0
bool AdjustInquisitionStartCharges::Apply(GameCore::Player::Religion& player) const {
    player.SetStartInquisitionCharges(amount);
    return true;
}

// Linux XP2 RVA 0x23a55d0
bool AdjustInquisitionStartCharges::Remove(GameCore::Player::Religion& player) const {
    player.SetStartInquisitionCharges(-1);
    return true;
}

// Linux XP2 RVA 0x23a55f0
bool AdjustInquisitionStartCharges::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23568d0
bool AdjustUnitConvertsBarbarians::Initialize(std::optional<bool> value) {
    converts = value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x2356940
bool AdjustUnitConvertsBarbarians::Apply(Simulation::ApostleOperations::Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts != 0);
    return true;
}

// Linux XP2 RVA 0x2356970
bool AdjustUnitConvertsBarbarians::Remove(Simulation::ApostleOperations::Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts == 0);
    return true;
}

// Linux XP2 RVA 0x23a5500
const char* AdjustInquisitionStartCharges::GetTypeName() { return "EFFECT_ADJUST_INQUISITION_START_CHARGES"; }

// Linux XP2 RVA 0x23a5510
void AdjustInquisitionStartCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2583fd0
void AdjustInquisitionStartCharges::Construct() {
    /* XP2 assembly
    0x2583fd0: push   rbx
    0x2583fd1: mov    rbx,rdi
    0x2583fd4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2583fd9: mov    rax,QWORD PTR [rip+0x159a088]        # 3b1e068 <vtable for GameEffects::Effects::AdjustInquisitionStartCharges+0xcc410>
    0x2583fe0: add    rax,0x10
    0x2583fe4: mov    QWORD PTR [rbx],rax
    0x2583fe7: pop    rbx
    0x2583fe8: ret
    */
    ::xp2::unimplemented(0x2583fd0);
}

// Linux XP2 RVA 0x23568b0
const char* AdjustUnitConvertsBarbarians::GetTypeName() { return "EFFECT_ADJUST_UNIT_CONVERTS_BARBARIANS"; }

// Linux XP2 RVA 0x23568c0
void AdjustUnitConvertsBarbarians::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b4710
void AdjustUnitConvertsBarbarians::Construct() {
    /* XP2 assembly
    0x24b4710: push   rbx
    0x24b4711: mov    rbx,rdi
    0x24b4714: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b4719: mov    rax,QWORD PTR [rip+0x1665f38]        # 3b1a658 <vtable for GameEffects::Effects::AdjustUnitConvertsBarbarians+0xd82a0>
    0x24b4720: add    rax,0x10
    0x24b4724: mov    QWORD PTR [rbx],rax
    0x24b4727: xorps  xmm0,xmm0
    0x24b472a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b472e: pop    rbx
    0x24b472f: ret
    */
    ::xp2::unimplemented(0x24b4710);
}

} // namespace GameEffects::Effects
