#include "GameEffects/Effects/CulturalIdentity.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace Simulation::Identity {
namespace {

Int negate(Int value) {
    return static_cast<Int>(0u - static_cast<std::uint32_t>(value));
}

Int q8(Int whole) {
    return static_cast<Int>(static_cast<std::uint32_t>(whole) << 8);
}

}  // namespace

// Linux XP2 RVA 0x2877ea0
void ChangeCountAlwaysLoyalFlags(GameCore::City::CulturalIdentity& city, const Context& w, Int delta) {
    city.always_loyal = static_cast<Int>(static_cast<std::uint32_t>(city.always_loyal) +
                                         static_cast<std::uint32_t>(delta));
    city.RecalculateConversionTrends(w);
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5bc0
bool AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Initialize(Simulation::Identity::Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5c40
bool AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Apply(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeExtraCapitalPressureRadius(amount);
    return true;
}

// Linux XP2 RVA 0x23a5c60
bool AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Remove(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeExtraCapitalPressureRadius(Simulation::Identity::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a77c0
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Initialize(Simulation::Identity::Int value_q8) {
    amount_q8 = value_q8;
    return true;
}

// Linux XP2 RVA 0x23a7850
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Apply(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeIdentityPerTurnForTradeRouteOrigin(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a7890
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Remove(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeIdentityPerTurnForTradeRouteOrigin(Simulation::Identity::negate(amount_q8));
    return true;
}

// Linux XP2 RVA 0x23a79d0
bool AdjustPlayerLoyaltyMartialLawModifier::Initialize(Simulation::Identity::Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7a50
bool AdjustPlayerLoyaltyMartialLawModifier::Apply(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeMartialLawModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a7a70
bool AdjustPlayerLoyaltyMartialLawModifier::Remove(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeMartialLawModifier(Simulation::Identity::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a7b80
bool AdjustPlayerPostCombatLoyalty::Initialize(Simulation::Identity::Int value_q8, bool local, Simulation::Identity::Int golden_q8) {
    amount = value_q8 >> 8;
    affect_local = local;
    additional_golden_age = golden_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7c80
bool AdjustPlayerPostCombatLoyalty::Apply(GameCore::Player::CulturalIdentity& player) const {
    if (affect_local) player.ChangePostCombatLocalLoyalty(amount);
    else player.ChangePostCombatForeignLoyalty(amount);
    player.ChangeAdditionalGoldenAgePostCombatLoyalty(additional_golden_age);
    return true;
}

// Linux XP2 RVA 0x23a7cd0
bool AdjustPlayerPostCombatLoyalty::Remove(GameCore::Player::CulturalIdentity& player) const {
    if (affect_local) player.ChangePostCombatLocalLoyalty(Simulation::Identity::negate(amount));
    else player.ChangePostCombatForeignLoyalty(Simulation::Identity::negate(amount));
    player.ChangeAdditionalGoldenAgePostCombatLoyalty(Simulation::Identity::negate(additional_golden_age));
    return true;
}

// Linux XP2 RVA 0x23a7dd0
bool AdjustPlayerPostPillageLoyalty::Initialize(Simulation::Identity::Int value_q8, bool local) {
    amount = value_q8 >> 8;
    affect_local = local;
    return true;
}

// Linux XP2 RVA 0x23a7e80
bool AdjustPlayerPostPillageLoyalty::Apply(GameCore::Player::CulturalIdentity& player) const {
    if (affect_local) player.ChangePostPillageLocalLoyalty(amount);
    else player.ChangePostPillageForeignLoyalty(amount);
    return true;
}

// Linux XP2 RVA 0x23a7ec0
bool AdjustPlayerPostPillageLoyalty::Remove(GameCore::Player::CulturalIdentity& player) const {
    if (affect_local) player.ChangePostPillageLocalLoyalty(Simulation::Identity::negate(amount));
    else player.ChangePostPillageForeignLoyalty(Simulation::Identity::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d5050
bool AdjustPlayerSkipFreeCityStepModifier::Initialize(bool value) {
    skip = value;
    return true;
}

// Linux XP2 RVA 0x23d50b0
bool AdjustPlayerSkipFreeCityStepModifier::Apply(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeGetSkipFreeCityStep(skip ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d50e0
bool AdjustPlayerSkipFreeCityStepModifier::Remove(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeGetSkipFreeCityStep(skip ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d26d0
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Initialize() {
    return true;
}

// Linux XP2 RVA 0x23d26e0
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Apply(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeAlwaysLoyalCoastalHomeContinentCount(1);
    return true;
}

// Linux XP2 RVA 0x23d2700
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Remove(GameCore::Player::CulturalIdentity& player) const {
    player.ChangeAlwaysLoyalCoastalHomeContinentCount(-1);
    return true;
}

// Linux XP2 RVA 0x23d1710
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Initialize(
    Simulation::Identity::Int value_q8, bool domestic_cities, bool foreign_cities) {
    amount_q8 = value_q8;
    domestic = domestic_cities;
    foreign = foreign_cities;
    return true;
}

// Linux XP2 RVA 0x23d17f0
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Apply(GameCore::Player::CulturalIdentity& player) const {
    if (domestic) player.ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(amount_q8);
    if (foreign) player.ChangeForeignIdentityPerTurnFromNearbyGreatWorks(amount_q8);
    return false;
}

// Linux XP2 RVA 0x23d1870
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Remove(GameCore::Player::CulturalIdentity& player) const {
    if (domestic) player.ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(Simulation::Identity::negate(amount_q8));
    if (foreign) player.ChangeForeignIdentityPerTurnFromNearbyGreatWorks(Simulation::Identity::negate(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23d1910
bool AdjustIdentityPerTurnFromNearbyWonders::Initialize(
    Simulation::Identity::Int value_q8, bool domestic_cities, bool foreign_cities) {
    amount_q8 = value_q8;
    domestic = domestic_cities;
    foreign = foreign_cities;
    return true;
}

// Linux XP2 RVA 0x23d19f0
bool AdjustIdentityPerTurnFromNearbyWonders::Apply(GameCore::Player::CulturalIdentity& player) const {
    if (domestic) player.ChangeDomesticIdentityPerTurnFromNearbyWonders(amount_q8);
    if (foreign) player.ChangeForeignIdentityPerTurnFromNearbyWonders(amount_q8);
    return false;
}

// Linux XP2 RVA 0x23d1a70
bool AdjustIdentityPerTurnFromNearbyWonders::Remove(GameCore::Player::CulturalIdentity& player) const {
    if (domestic) player.ChangeDomesticIdentityPerTurnFromNearbyWonders(Simulation::Identity::negate(amount_q8));
    if (foreign) player.ChangeForeignIdentityPerTurnFromNearbyWonders(Simulation::Identity::negate(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23a2900
bool AdjustCityAlwaysLoyal::Initialize(bool value) {
    always_loyal = value;
    return true;
}

// Linux XP2 RVA 0x23a2960
bool AdjustCityAlwaysLoyal::Apply(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const {
    Simulation::Identity::ChangeCountAlwaysLoyalFlags(city, w, always_loyal);
    return true;
}

// Linux XP2 RVA 0x23a2980
bool AdjustCityAlwaysLoyal::Remove(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const {
    Simulation::Identity::ChangeCountAlwaysLoyalFlags(city, w, -always_loyal);
    return true;
}

// Linux XP2 RVA 0x23a3010
bool AdjustCityIdentityPerCitizen::Initialize(Simulation::Identity::Int value_q8) {
    amount_q8 = value_q8;
    return true;
}

// Linux XP2 RVA 0x23a30a0
bool AdjustCityIdentityPerCitizen::Apply(GameCore::City::CulturalIdentity& city) const {
    city.ChangeExtraIdentityPerTurnPerCitizen(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a30e0
bool AdjustCityIdentityPerCitizen::Remove(GameCore::City::CulturalIdentity& city) const {
    city.ChangeExtraIdentityPerTurnPerCitizen(Simulation::Identity::negate(amount_q8));
    return true;
}

// Linux XP2 RVA 0x23a3140
bool AdjustCityIdentityPerTurn::Initialize(Simulation::Identity::Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a31c0
bool AdjustCityIdentityPerTurn::Apply(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const {
    city.ChangeIdentityPerTurnFromModifiers(w, Simulation::Identity::q8(amount));
    return true;
}

// Linux XP2 RVA 0x23a3200
bool AdjustCityIdentityPerTurn::Remove(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const {
    city.ChangeIdentityPerTurnFromModifiers(w, Simulation::Identity::q8(Simulation::Identity::negate(amount)));
    return true;
}

// Linux XP2 RVA 0x23a3240
bool AdjustCityIdentityPerTurn::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23a3270
bool AdjustCityIdentityPressure::Initialize(Simulation::Identity::Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a32f0
bool AdjustCityIdentityPressure::Apply(GameCore::City::CulturalIdentity& city) const {
    city.ChangeIdentityPressureFromModifiers(Simulation::Identity::q8(amount));
    return true;
}

// Linux XP2 RVA 0x23a3330
bool AdjustCityIdentityPressure::Remove(GameCore::City::CulturalIdentity& city) const {
    city.ChangeIdentityPressureFromModifiers(Simulation::Identity::q8(Simulation::Identity::negate(amount)));
    return true;
}

// Linux XP2 RVA 0x23a3390
bool AdjustCityIdentityPressureFromAges::Initialize(Simulation::Identity::Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a3410
bool AdjustCityIdentityPressureFromAges::Apply(GameCore::City::CulturalIdentity& city) const {
    city.ChangeIdentityPressureFromAges(Simulation::Identity::q8(amount));
    return true;
}

// Linux XP2 RVA 0x23a3450
bool AdjustCityIdentityPressureFromAges::Remove(GameCore::City::CulturalIdentity& city) const {
    city.ChangeIdentityPressureFromAges(Simulation::Identity::q8(Simulation::Identity::negate(amount)));
    return true;
}

// Linux XP2 RVA 0x23d1d00
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Initialize(Simulation::Identity::Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d1d80
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Apply(GameCore::City::CulturalIdentity& city) const {
    city.ChangeLoyaltyFromGreatWorksCitizen(amount);
    return true;
}

// Linux XP2 RVA 0x23d1da0
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Remove(GameCore::City::CulturalIdentity& city) const {
    city.ChangeLoyaltyFromGreatWorksCitizen(Simulation::Identity::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ae100
bool GrantCityLoyalty::Initialize(Simulation::Identity::Int value_q8) {
    amount_q8 = value_q8;
    return true;
}

// Linux XP2 RVA 0x23ae190
bool GrantCityLoyalty::Apply(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const {
    city.ChangeLoyalty(w, amount_q8);
    return false;
}

// Linux XP2 RVA 0x23ae1d0
bool GrantCityLoyalty::Remove(GameCore::City::CulturalIdentity&) const {
    return false;
}

// Linux XP2 RVA 0x23ae1e0
bool GrantCityLoyalty::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23a28e0
const char* AdjustCityAlwaysLoyal::GetTypeName() { return "EFFECT_ADJUST_CITY_ALWAYS_LOYAL"; }

// Linux XP2 RVA 0x23a28f0
void AdjustCityAlwaysLoyal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2577cb0
void AdjustCityAlwaysLoyal::Construct() {
    /* XP2 assembly
    0x2577cb0: push   rbx
    0x2577cb1: mov    rbx,rdi
    0x2577cb4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2577cb9: mov    rax,QWORD PTR [rip+0x15a53a0]        # 3b1d060 <vtable for GameEffects::Effects::AdjustCityAlwaysLoyal+0xcca88>
    0x2577cc0: add    rax,0x10
    0x2577cc4: mov    QWORD PTR [rbx],rax
    0x2577cc7: pop    rbx
    0x2577cc8: ret
    */
    ::xp2::unimplemented(0x2577cb0);
}

// Linux XP2 RVA 0x23a2ff0
const char* AdjustCityIdentityPerCitizen::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PER_CITIZEN"; }

// Linux XP2 RVA 0x23a3000
void AdjustCityIdentityPerCitizen::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257a7e0
void AdjustCityIdentityPerCitizen::Construct() {
    /* XP2 assembly
    0x257a7e0: push   rbx
    0x257a7e1: mov    rbx,rdi
    0x257a7e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257a7e9: mov    rax,QWORD PTR [rip+0x158d4a8]        # 3b07c98 <vtable for GameEffects::Effects::AdjustCityIdentityPerCitizen+0xb71c0>
    0x257a7f0: add    rax,0x10
    0x257a7f4: mov    QWORD PTR [rbx],rax
    0x257a7f7: add    rbx,0x8
    0x257a7fb: mov    rdi,rbx
    0x257a7fe: pop    rbx
    0x257a7ff: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x257a7e0);
}

// Linux XP2 RVA 0x23a3120
const char* AdjustCityIdentityPerTurn::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PER_TURN"; }

// Linux XP2 RVA 0x23a3130
void AdjustCityIdentityPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257ad50
void AdjustCityIdentityPerTurn::Construct() {
    /* XP2 assembly
    0x257ad50: push   rbx
    0x257ad51: mov    rbx,rdi
    0x257ad54: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257ad59: mov    rax,QWORD PTR [rip+0x159ff98]        # 3b1acf8 <vtable for GameEffects::Effects::AdjustCityIdentityPerTurn+0xca180>
    0x257ad60: add    rax,0x10
    0x257ad64: mov    QWORD PTR [rbx],rax
    0x257ad67: pop    rbx
    0x257ad68: ret
    */
    ::xp2::unimplemented(0x257ad50);
}

// Linux XP2 RVA 0x23a3250
const char* AdjustCityIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23a3260
void AdjustCityIdentityPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257b2b0
void AdjustCityIdentityPressure::Construct() {
    /* XP2 assembly
    0x257b2b0: push   rbx
    0x257b2b1: mov    rbx,rdi
    0x257b2b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257b2b9: mov    rax,QWORD PTR [rip+0x15971b0]        # 3b12470 <vtable for GameEffects::Effects::AdjustCityIdentityPressure+0xc1858>
    0x257b2c0: add    rax,0x10
    0x257b2c4: mov    QWORD PTR [rbx],rax
    0x257b2c7: pop    rbx
    0x257b2c8: ret
    */
    ::xp2::unimplemented(0x257b2b0);
}

// Linux XP2 RVA 0x23a3370
const char* AdjustCityIdentityPressureFromAges::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE_FROM_AGES"; }

// Linux XP2 RVA 0x23a3380
void AdjustCityIdentityPressureFromAges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257b810
void AdjustCityIdentityPressureFromAges::Construct() {
    /* XP2 assembly
    0x257b810: push   rbx
    0x257b811: mov    rbx,rdi
    0x257b814: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257b819: mov    rax,QWORD PTR [rip+0x159d740]        # 3b18f60 <vtable for GameEffects::Effects::AdjustCityIdentityPressureFromAges+0xc82a8>
    0x257b820: add    rax,0x10
    0x257b824: mov    QWORD PTR [rbx],rax
    0x257b827: pop    rbx
    0x257b828: ret
    */
    ::xp2::unimplemented(0x257b810);
}

// Linux XP2 RVA 0x23d16f0
const char* AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeName() { return "EFFECT_ADJUST_IDENTITY_PER_TURN_FROM_NEARBY_GREAT_WORKS"; }

// Linux XP2 RVA 0x23d1700
void AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f68c0
void AdjustIdentityPerTurnFromNearbyGreatWorks::Construct() {
    /* XP2 assembly
    0x25f68c0: push   rbx
    0x25f68c1: mov    rbx,rdi
    0x25f68c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f68c9: mov    rax,QWORD PTR [rip+0x1519190]        # 3b0fa60 <vtable for GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks+0xb5978>
    0x25f68d0: add    rax,0x10
    0x25f68d4: mov    QWORD PTR [rbx],rax
    0x25f68d7: add    rbx,0xc
    0x25f68db: mov    rdi,rbx
    0x25f68de: pop    rbx
    0x25f68df: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x25f68c0);
}

// Linux XP2 RVA 0x23d18f0
const char* AdjustIdentityPerTurnFromNearbyWonders::GetTypeName() { return "EFFECT_ADJUST_IDENTITY_PER_TURN_FROM_NEARBY_WONDERS"; }

// Linux XP2 RVA 0x23d1900
void AdjustIdentityPerTurnFromNearbyWonders::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f6e60
void AdjustIdentityPerTurnFromNearbyWonders::Construct() {
    /* XP2 assembly
    0x25f6e60: push   rbx
    0x25f6e61: mov    rbx,rdi
    0x25f6e64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f6e69: mov    rax,QWORD PTR [rip+0x1526fc0]        # 3b1de30 <vtable for GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders+0xc3ca8>
    0x25f6e70: add    rax,0x10
    0x25f6e74: mov    QWORD PTR [rbx],rax
    0x25f6e77: add    rbx,0xc
    0x25f6e7b: mov    rdi,rbx
    0x25f6e7e: pop    rbx
    0x25f6e7f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x25f6e60);
}

// Linux XP2 RVA 0x23d1ce0
const char* AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeName() { return "EFFECT_ADJUST_LOYALTY_FROM_GREAT_WORKS_CITIZENS"; }

// Linux XP2 RVA 0x23d1cf0
void AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f7e90
void AdjustLoyaltyFromGreatWorksCitizenModifier::Construct() {
    /* XP2 assembly
    0x25f7e90: push   rbx
    0x25f7e91: mov    rbx,rdi
    0x25f7e94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f7e99: mov    rax,QWORD PTR [rip+0x15220c0]        # 3b19f60 <vtable for GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier+0xbfbf8>
    0x25f7ea0: add    rax,0x10
    0x25f7ea4: mov    QWORD PTR [rbx],rax
    0x25f7ea7: pop    rbx
    0x25f7ea8: ret
    */
    ::xp2::unimplemented(0x25f7e90);
}

// Linux XP2 RVA 0x23d26b0
const char* AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_LOYAL_COASTAL_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23d26c0
void AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fa970
void AdjustPlayerAlwaysLoyalCoastalHomeContinent::Construct() {
    /* XP2 assembly
    0x25fa970: push   rbx
    0x25fa971: mov    rbx,rdi
    0x25fa974: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fa979: mov    rax,QWORD PTR [rip+0x150fbd0]        # 3b0a550 <vtable for GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent+0xafce8>
    0x25fa980: add    rax,0x10
    0x25fa984: mov    QWORD PTR [rbx],rax
    0x25fa987: pop    rbx
    0x25fa988: ret
    */
    ::xp2::unimplemented(0x25fa970);
}

// Linux XP2 RVA 0x23a5ba0
const char* AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CULTURAL_IDENTITY_PRESSURE_RADIUS_FROM_CAPITAL"; }

// Linux XP2 RVA 0x23a5bb0
void AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2586570
void AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Construct() {
    /* XP2 assembly
    0x2586570: push   rbx
    0x2586571: mov    rbx,rdi
    0x2586574: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2586579: mov    rax,QWORD PTR [rip+0x1586588]        # 3b0cb08 <vtable for GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital+0xbaa50>
    0x2586580: add    rax,0x10
    0x2586584: mov    QWORD PTR [rbx],rax
    0x2586587: pop    rbx
    0x2586588: ret
    */
    ::xp2::unimplemented(0x2586570);
}

// Linux XP2 RVA 0x23a77a0
const char* AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IDENTITY_PER_TURN_FOR_DOMESTIC_TRADE_ROUTE_ORIGIN"; }

// Linux XP2 RVA 0x23a77b0
void AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x258e6a0
void AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Construct() {
    /* XP2 assembly
    0x258e6a0: push   rbx
    0x258e6a1: mov    rbx,rdi
    0x258e6a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258e6a9: mov    rax,QWORD PTR [rip+0x157b9f0]        # 3b0a0a0 <vtable for GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin+0xb70e8>
    0x258e6b0: add    rax,0x10
    0x258e6b4: mov    QWORD PTR [rbx],rax
    0x258e6b7: add    rbx,0x8
    0x258e6bb: mov    rdi,rbx
    0x258e6be: pop    rbx
    0x258e6bf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x258e6a0);
}

// Linux XP2 RVA 0x23a79b0
const char* AdjustPlayerLoyaltyMartialLawModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LOYALTY_MARTIAL_LAW_MODIFIER"; }

// Linux XP2 RVA 0x23a79c0
void AdjustPlayerLoyaltyMartialLawModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x258f170
void AdjustPlayerLoyaltyMartialLawModifier::Construct() {
    /* XP2 assembly
    0x258f170: push   rbx
    0x258f171: mov    rbx,rdi
    0x258f174: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258f179: mov    rax,QWORD PTR [rip+0x158b090]        # 3b1a210 <vtable for GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier+0xc7118>
    0x258f180: add    rax,0x10
    0x258f184: mov    QWORD PTR [rbx],rax
    0x258f187: pop    rbx
    0x258f188: ret
    */
    ::xp2::unimplemented(0x258f170);
}

// Linux XP2 RVA 0x23a7a90
const char* AdjustPlayerPostCombatLoyalty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POST_COMBAT_LOYALTY"; }

// Linux XP2 RVA 0x23a7aa0
void AdjustPlayerPostCombatLoyalty::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerPostCombatLoyalty");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Effect for setting the post combat city loyalty change");
    info.Argument("Amount")
        .Description("The delta amount to change the city's current Loyalty")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("AffectLocal")
        .Description("If true, the effect will apply to the victor's city, if false it will apply to the enemy's city")
        .ArgumentType("bool")
        .DefaultValue("true");
    info.Argument("AdditionalGoldenAge")
        .Description("Adds an additional amount against targets in a golden age")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// XP2 pending 0x258f6d0
void AdjustPlayerPostCombatLoyalty::Construct() {
    /* XP2 assembly
    0x258f6d0: push   rbx
    0x258f6d1: mov    rbx,rdi
    0x258f6d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258f6d9: mov    rax,QWORD PTR [rip+0x157fe90]        # 3b0f570 <vtable for GameEffects::Effects::AdjustPlayerPostCombatLoyalty+0xbc3d8>
    0x258f6e0: add    rax,0x10
    0x258f6e4: mov    QWORD PTR [rbx],rax
    0x258f6e7: pop    rbx
    0x258f6e8: ret
    */
    ::xp2::unimplemented(0x258f6d0);
}

// Linux XP2 RVA 0x23a7d20
const char* AdjustPlayerPostPillageLoyalty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POST_PILLAGE_LOYALTY"; }

// Linux XP2 RVA 0x23a7d30
void AdjustPlayerPostPillageLoyalty::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerPostPillageLoyalty");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Effect for setting the post pillage city loyalty change");
    info.Argument("Amount")
        .Description("The delta amount to change the city's current Loyalty")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("AffectLocal")
        .Description("If true, the effect will apply to the victor's city, if false it will apply to the enemy's city")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// XP2 pending 0x258fc30
void AdjustPlayerPostPillageLoyalty::Construct() {
    /* XP2 assembly
    0x258fc30: push   rbx
    0x258fc31: mov    rbx,rdi
    0x258fc34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258fc39: mov    rax,QWORD PTR [rip+0x1578b08]        # 3b08748 <vtable for GameEffects::Effects::AdjustPlayerPostPillageLoyalty+0xb5510>
    0x258fc40: add    rax,0x10
    0x258fc44: mov    QWORD PTR [rbx],rax
    0x258fc47: pop    rbx
    0x258fc48: ret
    */
    ::xp2::unimplemented(0x258fc30);
}

// Linux XP2 RVA 0x23d5030
const char* AdjustPlayerSkipFreeCityStepModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SKIP_FREE_CITY_STEP"; }

// Linux XP2 RVA 0x23d5040
void AdjustPlayerSkipFreeCityStepModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26051a0
void AdjustPlayerSkipFreeCityStepModifier::Construct() {
    /* XP2 assembly
    0x26051a0: push   rbx
    0x26051a1: mov    rbx,rdi
    0x26051a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26051a9: mov    rax,QWORD PTR [rip+0x15177a8]        # 3b1c958 <vtable for GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier+0xc0d70>
    0x26051b0: add    rax,0x10
    0x26051b4: mov    QWORD PTR [rbx],rax
    0x26051b7: pop    rbx
    0x26051b8: ret
    */
    ::xp2::unimplemented(0x26051a0);
}

// Linux XP2 RVA 0x23ae0e0
const char* GrantCityLoyalty::GetTypeName() { return "EFFECT_GRANT_CITY_LOYALTY"; }

// Linux XP2 RVA 0x23ae0f0
void GrantCityLoyalty::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25a0f40
void GrantCityLoyalty::Construct() {
    /* XP2 assembly
    0x25a0f40: push   rbx
    0x25a0f41: mov    rbx,rdi
    0x25a0f44: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a0f49: mov    rax,QWORD PTR [rip+0x157a0b0]        # 3b1b000 <vtable for GameEffects::Effects::GrantCityLoyalty+0xc5c98>
    0x25a0f50: add    rax,0x10
    0x25a0f54: mov    QWORD PTR [rbx],rax
    0x25a0f57: add    rbx,0x8
    0x25a0f5b: mov    rdi,rbx
    0x25a0f5e: pop    rbx
    0x25a0f5f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x25a0f40);
}

} // namespace GameEffects::Effects
