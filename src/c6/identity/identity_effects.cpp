#include "c6/identity/identity_effects.hpp"
#include "GameEffects/type_info.hpp"

namespace c6::identity {
namespace {

Int negate(Int value) {
    return static_cast<Int>(0u - static_cast<std::uint32_t>(value));
}

Int q8(Int whole) {
    return static_cast<Int>(static_cast<std::uint32_t>(whole) << 8);
}

}  // namespace

// Linux XP2 RVA 0x2877ea0
void ChangeCountAlwaysLoyalFlags(CulturalIdentity& city, const Context& w, Int delta) {
    city.always_loyal = static_cast<Int>(static_cast<std::uint32_t>(city.always_loyal) +
                                         static_cast<std::uint32_t>(delta));
    city.RecalculateConversionTrends(w);
}

// Linux XP2 RVA 0x23a5bc0
bool AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Initialize(Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5c40
bool AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Apply(Player& player) const {
    player.ChangeExtraCapitalPressureRadius(amount);
    return true;
}

// Linux XP2 RVA 0x23a5c60
bool AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Remove(Player& player) const {
    player.ChangeExtraCapitalPressureRadius(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a77c0
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Initialize(Int value_q8) {
    amount_q8 = value_q8;
    return true;
}

// Linux XP2 RVA 0x23a7850
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Apply(Player& player) const {
    player.ChangeIdentityPerTurnForTradeRouteOrigin(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a7890
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Remove(Player& player) const {
    player.ChangeIdentityPerTurnForTradeRouteOrigin(negate(amount_q8));
    return true;
}

// Linux XP2 RVA 0x23a79d0
bool AdjustPlayerLoyaltyMartialLawModifier::Initialize(Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7a50
bool AdjustPlayerLoyaltyMartialLawModifier::Apply(Player& player) const {
    player.ChangeMartialLawModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a7a70
bool AdjustPlayerLoyaltyMartialLawModifier::Remove(Player& player) const {
    player.ChangeMartialLawModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a7b80
bool AdjustPlayerPostCombatLoyalty::Initialize(Int value_q8, bool local, Int golden_q8) {
    amount = value_q8 >> 8;
    affect_local = local;
    additional_golden_age = golden_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7c80
bool AdjustPlayerPostCombatLoyalty::Apply(Player& player) const {
    if (affect_local) player.ChangePostCombatLocalLoyalty(amount);
    else player.ChangePostCombatForeignLoyalty(amount);
    player.ChangeAdditionalGoldenAgePostCombatLoyalty(additional_golden_age);
    return true;
}

// Linux XP2 RVA 0x23a7cd0
bool AdjustPlayerPostCombatLoyalty::Remove(Player& player) const {
    if (affect_local) player.ChangePostCombatLocalLoyalty(negate(amount));
    else player.ChangePostCombatForeignLoyalty(negate(amount));
    player.ChangeAdditionalGoldenAgePostCombatLoyalty(negate(additional_golden_age));
    return true;
}

// Linux XP2 RVA 0x23a7dd0
bool AdjustPlayerPostPillageLoyalty::Initialize(Int value_q8, bool local) {
    amount = value_q8 >> 8;
    affect_local = local;
    return true;
}

// Linux XP2 RVA 0x23a7e80
bool AdjustPlayerPostPillageLoyalty::Apply(Player& player) const {
    if (affect_local) player.ChangePostPillageLocalLoyalty(amount);
    else player.ChangePostPillageForeignLoyalty(amount);
    return true;
}

// Linux XP2 RVA 0x23a7ec0
bool AdjustPlayerPostPillageLoyalty::Remove(Player& player) const {
    if (affect_local) player.ChangePostPillageLocalLoyalty(negate(amount));
    else player.ChangePostPillageForeignLoyalty(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d5050
bool AdjustPlayerSkipFreeCityStepModifier::Initialize(bool value) {
    skip = value;
    return true;
}

// Linux XP2 RVA 0x23d50b0
bool AdjustPlayerSkipFreeCityStepModifier::Apply(Player& player) const {
    player.ChangeGetSkipFreeCityStep(skip ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d50e0
bool AdjustPlayerSkipFreeCityStepModifier::Remove(Player& player) const {
    player.ChangeGetSkipFreeCityStep(skip ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d26d0
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Initialize() {
    return true;
}

// Linux XP2 RVA 0x23d26e0
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Apply(Player& player) const {
    player.ChangeAlwaysLoyalCoastalHomeContinentCount(1);
    return true;
}

// Linux XP2 RVA 0x23d2700
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Remove(Player& player) const {
    player.ChangeAlwaysLoyalCoastalHomeContinentCount(-1);
    return true;
}

// Linux XP2 RVA 0x23d1710
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Initialize(
    Int value_q8, bool domestic_cities, bool foreign_cities) {
    amount_q8 = value_q8;
    domestic = domestic_cities;
    foreign = foreign_cities;
    return true;
}

// Linux XP2 RVA 0x23d17f0
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Apply(Player& player) const {
    if (domestic) player.ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(amount_q8);
    if (foreign) player.ChangeForeignIdentityPerTurnFromNearbyGreatWorks(amount_q8);
    return false;
}

// Linux XP2 RVA 0x23d1870
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Remove(Player& player) const {
    if (domestic) player.ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(negate(amount_q8));
    if (foreign) player.ChangeForeignIdentityPerTurnFromNearbyGreatWorks(negate(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23d1910
bool AdjustIdentityPerTurnFromNearbyWonders::Initialize(
    Int value_q8, bool domestic_cities, bool foreign_cities) {
    amount_q8 = value_q8;
    domestic = domestic_cities;
    foreign = foreign_cities;
    return true;
}

// Linux XP2 RVA 0x23d19f0
bool AdjustIdentityPerTurnFromNearbyWonders::Apply(Player& player) const {
    if (domestic) player.ChangeDomesticIdentityPerTurnFromNearbyWonders(amount_q8);
    if (foreign) player.ChangeForeignIdentityPerTurnFromNearbyWonders(amount_q8);
    return false;
}

// Linux XP2 RVA 0x23d1a70
bool AdjustIdentityPerTurnFromNearbyWonders::Remove(Player& player) const {
    if (domestic) player.ChangeDomesticIdentityPerTurnFromNearbyWonders(negate(amount_q8));
    if (foreign) player.ChangeForeignIdentityPerTurnFromNearbyWonders(negate(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23a2900
bool AdjustCityAlwaysLoyal::Initialize(bool value) {
    always_loyal = value;
    return true;
}

// Linux XP2 RVA 0x23a2960
bool AdjustCityAlwaysLoyal::Apply(CulturalIdentity& city, const Context& w) const {
    ChangeCountAlwaysLoyalFlags(city, w, always_loyal);
    return true;
}

// Linux XP2 RVA 0x23a2980
bool AdjustCityAlwaysLoyal::Remove(CulturalIdentity& city, const Context& w) const {
    ChangeCountAlwaysLoyalFlags(city, w, -always_loyal);
    return true;
}

// Linux XP2 RVA 0x23a3010
bool AdjustCityIdentityPerCitizen::Initialize(Int value_q8) {
    amount_q8 = value_q8;
    return true;
}

// Linux XP2 RVA 0x23a30a0
bool AdjustCityIdentityPerCitizen::Apply(CulturalIdentity& city) const {
    city.ChangeExtraIdentityPerTurnPerCitizen(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a30e0
bool AdjustCityIdentityPerCitizen::Remove(CulturalIdentity& city) const {
    city.ChangeExtraIdentityPerTurnPerCitizen(negate(amount_q8));
    return true;
}

// Linux XP2 RVA 0x23a3140
bool AdjustCityIdentityPerTurn::Initialize(Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a31c0
bool AdjustCityIdentityPerTurn::Apply(CulturalIdentity& city, const Context& w) const {
    city.ChangeIdentityPerTurnFromModifiers(w, q8(amount));
    return true;
}

// Linux XP2 RVA 0x23a3200
bool AdjustCityIdentityPerTurn::Remove(CulturalIdentity& city, const Context& w) const {
    city.ChangeIdentityPerTurnFromModifiers(w, q8(negate(amount)));
    return true;
}

// Linux XP2 RVA 0x23a3240
bool AdjustCityIdentityPerTurn::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23a3270
bool AdjustCityIdentityPressure::Initialize(Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a32f0
bool AdjustCityIdentityPressure::Apply(CulturalIdentity& city) const {
    city.ChangeIdentityPressureFromModifiers(q8(amount));
    return true;
}

// Linux XP2 RVA 0x23a3330
bool AdjustCityIdentityPressure::Remove(CulturalIdentity& city) const {
    city.ChangeIdentityPressureFromModifiers(q8(negate(amount)));
    return true;
}

// Linux XP2 RVA 0x23a3390
bool AdjustCityIdentityPressureFromAges::Initialize(Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a3410
bool AdjustCityIdentityPressureFromAges::Apply(CulturalIdentity& city) const {
    city.ChangeIdentityPressureFromAges(q8(amount));
    return true;
}

// Linux XP2 RVA 0x23a3450
bool AdjustCityIdentityPressureFromAges::Remove(CulturalIdentity& city) const {
    city.ChangeIdentityPressureFromAges(q8(negate(amount)));
    return true;
}

// Linux XP2 RVA 0x23d1d00
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Initialize(Int value_q8) {
    amount = value_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d1d80
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Apply(CulturalIdentity& city) const {
    city.ChangeLoyaltyFromGreatWorksCitizen(amount);
    return true;
}

// Linux XP2 RVA 0x23d1da0
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Remove(CulturalIdentity& city) const {
    city.ChangeLoyaltyFromGreatWorksCitizen(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ae100
bool GrantCityLoyalty::Initialize(Int value_q8) {
    amount_q8 = value_q8;
    return true;
}

// Linux XP2 RVA 0x23ae190
bool GrantCityLoyalty::Apply(CulturalIdentity& city, const Context& w) const {
    city.ChangeLoyalty(w, amount_q8);
    return false;
}

// Linux XP2 RVA 0x23ae1d0
bool GrantCityLoyalty::Remove(CulturalIdentity&) const {
    return false;
}

// Linux XP2 RVA 0x23ae1e0
bool GrantCityLoyalty::SupportsRemove() const {
    return false;
}

}  // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23a28e0
const char* AdjustCityAlwaysLoyal::GetTypeName() { return "EFFECT_ADJUST_CITY_ALWAYS_LOYAL"; }

// Linux XP2 RVA 0x23a28f0
void AdjustCityAlwaysLoyal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24359f0
void AdjustCityAlwaysLoyal::Destruct() {
    /* XP2 assembly
    0x24359f0: push   rbx
    0x24359f1: mov    rbx,rdi
    0x24359f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24359f9: mov    rdi,rbx
    0x24359fc: pop    rbx
    0x24359fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24359f0);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23a2ff0
const char* AdjustCityIdentityPerCitizen::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PER_CITIZEN"; }

// Linux XP2 RVA 0x23a3000
void AdjustCityIdentityPerCitizen::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2435af0
void AdjustCityIdentityPerCitizen::Destruct() {
    /* XP2 assembly
    0x2435af0: push   rbx
    0x2435af1: mov    rbx,rdi
    0x2435af4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435af9: mov    rdi,rbx
    0x2435afc: pop    rbx
    0x2435afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2435af0);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23a3120
const char* AdjustCityIdentityPerTurn::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PER_TURN"; }

// Linux XP2 RVA 0x23a3130
void AdjustCityIdentityPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2435b10
void AdjustCityIdentityPerTurn::Destruct() {
    /* XP2 assembly
    0x2435b10: push   rbx
    0x2435b11: mov    rbx,rdi
    0x2435b14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b19: mov    rdi,rbx
    0x2435b1c: pop    rbx
    0x2435b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2435b10);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23a3250
const char* AdjustCityIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23a3260
void AdjustCityIdentityPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2435b30
void AdjustCityIdentityPressure::Destruct() {
    /* XP2 assembly
    0x2435b30: push   rbx
    0x2435b31: mov    rbx,rdi
    0x2435b34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b39: mov    rdi,rbx
    0x2435b3c: pop    rbx
    0x2435b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2435b30);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23a3370
const char* AdjustCityIdentityPressureFromAges::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE_FROM_AGES"; }

// Linux XP2 RVA 0x23a3380
void AdjustCityIdentityPressureFromAges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2435b50
void AdjustCityIdentityPressureFromAges::Destruct() {
    /* XP2 assembly
    0x2435b50: push   rbx
    0x2435b51: mov    rbx,rdi
    0x2435b54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b59: mov    rdi,rbx
    0x2435b5c: pop    rbx
    0x2435b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2435b50);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23d16f0
const char* AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeName() { return "EFFECT_ADJUST_IDENTITY_PER_TURN_FROM_NEARBY_GREAT_WORKS"; }

// Linux XP2 RVA 0x23d1700
void AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2437ac0
void AdjustIdentityPerTurnFromNearbyGreatWorks::Destruct() {
    /* XP2 assembly
    0x2437ac0: push   rbx
    0x2437ac1: mov    rbx,rdi
    0x2437ac4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ac9: mov    rdi,rbx
    0x2437acc: pop    rbx
    0x2437acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2437ac0);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23d18f0
const char* AdjustIdentityPerTurnFromNearbyWonders::GetTypeName() { return "EFFECT_ADJUST_IDENTITY_PER_TURN_FROM_NEARBY_WONDERS"; }

// Linux XP2 RVA 0x23d1900
void AdjustIdentityPerTurnFromNearbyWonders::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2437ae0
void AdjustIdentityPerTurnFromNearbyWonders::Destruct() {
    /* XP2 assembly
    0x2437ae0: push   rbx
    0x2437ae1: mov    rbx,rdi
    0x2437ae4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ae9: mov    rdi,rbx
    0x2437aec: pop    rbx
    0x2437aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2437ae0);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23d1ce0
const char* AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeName() { return "EFFECT_ADJUST_LOYALTY_FROM_GREAT_WORKS_CITIZENS"; }

// Linux XP2 RVA 0x23d1cf0
void AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2437b40
void AdjustLoyaltyFromGreatWorksCitizenModifier::Destruct() {
    /* XP2 assembly
    0x2437b40: push   rbx
    0x2437b41: mov    rbx,rdi
    0x2437b44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b49: mov    rdi,rbx
    0x2437b4c: pop    rbx
    0x2437b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2437b40);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23d26b0
const char* AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_LOYAL_COASTAL_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23d26c0
void AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2437c40
void AdjustPlayerAlwaysLoyalCoastalHomeContinent::Destruct() {
    /* XP2 assembly
    0x2437c40: push   rbx
    0x2437c41: mov    rbx,rdi
    0x2437c44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c49: mov    rdi,rbx
    0x2437c4c: pop    rbx
    0x2437c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2437c40);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23a5ba0
const char* AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CULTURAL_IDENTITY_PRESSURE_RADIUS_FROM_CAPITAL"; }

// Linux XP2 RVA 0x23a5bb0
void AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2435fb0
void AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Destruct() {
    /* XP2 assembly
    0x2435fb0: push   rbx
    0x2435fb1: mov    rbx,rdi
    0x2435fb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435fb9: mov    rdi,rbx
    0x2435fbc: pop    rbx
    0x2435fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2435fb0);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23a77a0
const char* AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IDENTITY_PER_TURN_FOR_DOMESTIC_TRADE_ROUTE_ORIGIN"; }

// Linux XP2 RVA 0x23a77b0
void AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24362b0
void AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Destruct() {
    /* XP2 assembly
    0x24362b0: push   rbx
    0x24362b1: mov    rbx,rdi
    0x24362b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24362b9: mov    rdi,rbx
    0x24362bc: pop    rbx
    0x24362bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24362b0);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23a79b0
const char* AdjustPlayerLoyaltyMartialLawModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LOYALTY_MARTIAL_LAW_MODIFIER"; }

// Linux XP2 RVA 0x23a79c0
void AdjustPlayerLoyaltyMartialLawModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24362f0
void AdjustPlayerLoyaltyMartialLawModifier::Destruct() {
    /* XP2 assembly
    0x24362f0: push   rbx
    0x24362f1: mov    rbx,rdi
    0x24362f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24362f9: mov    rdi,rbx
    0x24362fc: pop    rbx
    0x24362fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24362f0);
}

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

} // namespace c6::identity

namespace c6::identity {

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

// XP2 pending 0x2436310
void AdjustPlayerPostCombatLoyalty::Destruct() {
    /* XP2 assembly
    0x2436310: push   rbx
    0x2436311: mov    rbx,rdi
    0x2436314: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436319: mov    rdi,rbx
    0x243631c: pop    rbx
    0x243631d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436310);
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

} // namespace c6::identity

namespace c6::identity {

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

// XP2 pending 0x2436330
void AdjustPlayerPostPillageLoyalty::Destruct() {
    /* XP2 assembly
    0x2436330: push   rbx
    0x2436331: mov    rbx,rdi
    0x2436334: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436339: mov    rdi,rbx
    0x243633c: pop    rbx
    0x243633d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436330);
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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23d5030
const char* AdjustPlayerSkipFreeCityStepModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SKIP_FREE_CITY_STEP"; }

// Linux XP2 RVA 0x23d5040
void AdjustPlayerSkipFreeCityStepModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2438040
void AdjustPlayerSkipFreeCityStepModifier::Destruct() {
    /* XP2 assembly
    0x2438040: push   rbx
    0x2438041: mov    rbx,rdi
    0x2438044: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438049: mov    rdi,rbx
    0x243804c: pop    rbx
    0x243804d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438040);
}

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

} // namespace c6::identity

namespace c6::identity {

// Linux XP2 RVA 0x23ae0e0
const char* GrantCityLoyalty::GetTypeName() { return "EFFECT_GRANT_CITY_LOYALTY"; }

// Linux XP2 RVA 0x23ae0f0
void GrantCityLoyalty::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2436d30
void GrantCityLoyalty::Destruct() {
    /* XP2 assembly
    0x2436d30: push   rbx
    0x2436d31: mov    rbx,rdi
    0x2436d34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436d39: mov    rdi,rbx
    0x2436d3c: pop    rbx
    0x2436d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436d30);
}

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

} // namespace c6::identity
