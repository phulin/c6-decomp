#include "c6/identity_effects.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAlwaysLoyal
// XP2 pending 0x24359f0
c6::identity::AdjustCityAlwaysLoyal::~AdjustCityAlwaysLoyal() {
    /* XP2 assembly
    0x24359f0: push   rbx
    0x24359f1: mov    rbx,rdi
    0x24359f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24359f9: mov    rdi,rbx
    0x24359fc: pop    rbx
    0x24359fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24359f0";
}
// XP2 pending 0x2577cb0
c6::identity::AdjustCityAlwaysLoyal::AdjustCityAlwaysLoyal() {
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
    throw "TODO: reconstruct 0x2577cb0";
}
// XP2 pending 0x23a28e0
const char * c6::identity::AdjustCityAlwaysLoyal::GetTypeName() {
    /* XP2 assembly
    0x23a28e0: lea    rax,[rip+0xafb536]        # 2e9de1d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x86ed>
    0x23a28e7: ret
    */
    throw "TODO: reconstruct 0x23a28e0";
}
// XP2 pending 0x23a28f0
void c6::identity::AdjustCityAlwaysLoyal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a28f0: ret
    */
    throw "TODO: reconstruct 0x23a28f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPerCitizen
// XP2 pending 0x2435af0
c6::identity::AdjustCityIdentityPerCitizen::~AdjustCityIdentityPerCitizen() {
    /* XP2 assembly
    0x2435af0: push   rbx
    0x2435af1: mov    rbx,rdi
    0x2435af4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435af9: mov    rdi,rbx
    0x2435afc: pop    rbx
    0x2435afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435af0";
}
// XP2 pending 0x257a7e0
c6::identity::AdjustCityIdentityPerCitizen::AdjustCityIdentityPerCitizen() {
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
    throw "TODO: reconstruct 0x257a7e0";
}
// XP2 pending 0x23a2ff0
const char * c6::identity::AdjustCityIdentityPerCitizen::GetTypeName() {
    /* XP2 assembly
    0x23a2ff0: lea    rax,[rip+0xafaeb0]        # 2e9dea7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8777>
    0x23a2ff7: ret
    */
    throw "TODO: reconstruct 0x23a2ff0";
}
// XP2 pending 0x23a3000
void c6::identity::AdjustCityIdentityPerCitizen::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3000: ret
    */
    throw "TODO: reconstruct 0x23a3000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPerTurn
// XP2 pending 0x2435b10
c6::identity::AdjustCityIdentityPerTurn::~AdjustCityIdentityPerTurn() {
    /* XP2 assembly
    0x2435b10: push   rbx
    0x2435b11: mov    rbx,rdi
    0x2435b14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b19: mov    rdi,rbx
    0x2435b1c: pop    rbx
    0x2435b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435b10";
}
// XP2 pending 0x257ad50
c6::identity::AdjustCityIdentityPerTurn::AdjustCityIdentityPerTurn() {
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
    throw "TODO: reconstruct 0x257ad50";
}
// XP2 pending 0x23a3120
const char * c6::identity::AdjustCityIdentityPerTurn::GetTypeName() {
    /* XP2 assembly
    0x23a3120: lea    rax,[rip+0xafada8]        # 2e9decf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x879f>
    0x23a3127: ret
    */
    throw "TODO: reconstruct 0x23a3120";
}
// XP2 pending 0x23a3130
void c6::identity::AdjustCityIdentityPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3130: ret
    */
    throw "TODO: reconstruct 0x23a3130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPressure
// XP2 pending 0x2435b30
c6::identity::AdjustCityIdentityPressure::~AdjustCityIdentityPressure() {
    /* XP2 assembly
    0x2435b30: push   rbx
    0x2435b31: mov    rbx,rdi
    0x2435b34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b39: mov    rdi,rbx
    0x2435b3c: pop    rbx
    0x2435b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435b30";
}
// XP2 pending 0x257b2b0
c6::identity::AdjustCityIdentityPressure::AdjustCityIdentityPressure() {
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
    throw "TODO: reconstruct 0x257b2b0";
}
// XP2 pending 0x23a3250
const char * c6::identity::AdjustCityIdentityPressure::GetTypeName() {
    /* XP2 assembly
    0x23a3250: lea    rax,[rip+0xafac9d]        # 2e9def4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x87c4>
    0x23a3257: ret
    */
    throw "TODO: reconstruct 0x23a3250";
}
// XP2 pending 0x23a3260
void c6::identity::AdjustCityIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3260: ret
    */
    throw "TODO: reconstruct 0x23a3260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPressureFromAges
// XP2 pending 0x2435b50
c6::identity::AdjustCityIdentityPressureFromAges::~AdjustCityIdentityPressureFromAges() {
    /* XP2 assembly
    0x2435b50: push   rbx
    0x2435b51: mov    rbx,rdi
    0x2435b54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b59: mov    rdi,rbx
    0x2435b5c: pop    rbx
    0x2435b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435b50";
}
// XP2 pending 0x257b810
c6::identity::AdjustCityIdentityPressureFromAges::AdjustCityIdentityPressureFromAges() {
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
    throw "TODO: reconstruct 0x257b810";
}
// XP2 pending 0x23a3370
const char * c6::identity::AdjustCityIdentityPressureFromAges::GetTypeName() {
    /* XP2 assembly
    0x23a3370: lea    rax,[rip+0xafaba2]        # 2e9df19 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x87e9>
    0x23a3377: ret
    */
    throw "TODO: reconstruct 0x23a3370";
}
// XP2 pending 0x23a3380
void c6::identity::AdjustCityIdentityPressureFromAges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3380: ret
    */
    throw "TODO: reconstruct 0x23a3380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks
// XP2 pending 0x2437ac0
c6::identity::AdjustIdentityPerTurnFromNearbyGreatWorks::~AdjustIdentityPerTurnFromNearbyGreatWorks() {
    /* XP2 assembly
    0x2437ac0: push   rbx
    0x2437ac1: mov    rbx,rdi
    0x2437ac4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ac9: mov    rdi,rbx
    0x2437acc: pop    rbx
    0x2437acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437ac0";
}
// XP2 pending 0x25f68c0
c6::identity::AdjustIdentityPerTurnFromNearbyGreatWorks::AdjustIdentityPerTurnFromNearbyGreatWorks() {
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
    throw "TODO: reconstruct 0x25f68c0";
}
// XP2 pending 0x23d16f0
const char * c6::identity::AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeName() {
    /* XP2 assembly
    0x23d16f0: lea    rax,[rip+0xad1517]        # 2ea2c0e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd4de>
    0x23d16f7: ret
    */
    throw "TODO: reconstruct 0x23d16f0";
}
// XP2 pending 0x23d1700
void c6::identity::AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1700: ret
    */
    throw "TODO: reconstruct 0x23d1700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders
// XP2 pending 0x2437ae0
c6::identity::AdjustIdentityPerTurnFromNearbyWonders::~AdjustIdentityPerTurnFromNearbyWonders() {
    /* XP2 assembly
    0x2437ae0: push   rbx
    0x2437ae1: mov    rbx,rdi
    0x2437ae4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ae9: mov    rdi,rbx
    0x2437aec: pop    rbx
    0x2437aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437ae0";
}
// XP2 pending 0x25f6e60
c6::identity::AdjustIdentityPerTurnFromNearbyWonders::AdjustIdentityPerTurnFromNearbyWonders() {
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
    throw "TODO: reconstruct 0x25f6e60";
}
// XP2 pending 0x23d18f0
const char * c6::identity::AdjustIdentityPerTurnFromNearbyWonders::GetTypeName() {
    /* XP2 assembly
    0x23d18f0: lea    rax,[rip+0xad134f]        # 2ea2c46 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd516>
    0x23d18f7: ret
    */
    throw "TODO: reconstruct 0x23d18f0";
}
// XP2 pending 0x23d1900
void c6::identity::AdjustIdentityPerTurnFromNearbyWonders::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1900: ret
    */
    throw "TODO: reconstruct 0x23d1900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier
// XP2 pending 0x2437b40
c6::identity::AdjustLoyaltyFromGreatWorksCitizenModifier::~AdjustLoyaltyFromGreatWorksCitizenModifier() {
    /* XP2 assembly
    0x2437b40: push   rbx
    0x2437b41: mov    rbx,rdi
    0x2437b44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b49: mov    rdi,rbx
    0x2437b4c: pop    rbx
    0x2437b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437b40";
}
// XP2 pending 0x25f7e90
c6::identity::AdjustLoyaltyFromGreatWorksCitizenModifier::AdjustLoyaltyFromGreatWorksCitizenModifier() {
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
    throw "TODO: reconstruct 0x25f7e90";
}
// XP2 pending 0x23d1ce0
const char * c6::identity::AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeName() {
    /* XP2 assembly
    0x23d1ce0: lea    rax,[rip+0xad0fe2]        # 2ea2cc9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd599>
    0x23d1ce7: ret
    */
    throw "TODO: reconstruct 0x23d1ce0";
}
// XP2 pending 0x23d1cf0
void c6::identity::AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1cf0: ret
    */
    throw "TODO: reconstruct 0x23d1cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent
// XP2 pending 0x2437c40
c6::identity::AdjustPlayerAlwaysLoyalCoastalHomeContinent::~AdjustPlayerAlwaysLoyalCoastalHomeContinent() {
    /* XP2 assembly
    0x2437c40: push   rbx
    0x2437c41: mov    rbx,rdi
    0x2437c44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c49: mov    rdi,rbx
    0x2437c4c: pop    rbx
    0x2437c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437c40";
}
// XP2 pending 0x25fa970
c6::identity::AdjustPlayerAlwaysLoyalCoastalHomeContinent::AdjustPlayerAlwaysLoyalCoastalHomeContinent() {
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
    throw "TODO: reconstruct 0x25fa970";
}
// XP2 pending 0x23d26b0
const char * c6::identity::AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeName() {
    /* XP2 assembly
    0x23d26b0: lea    rax,[rip+0xad0747]        # 2ea2dfe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd6ce>
    0x23d26b7: ret
    */
    throw "TODO: reconstruct 0x23d26b0";
}
// XP2 pending 0x23d26c0
void c6::identity::AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d26c0: ret
    */
    throw "TODO: reconstruct 0x23d26c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital
// XP2 pending 0x2435fb0
c6::identity::AdjustPlayerCulturalIdentityPressureRadiusFromCapital::~AdjustPlayerCulturalIdentityPressureRadiusFromCapital() {
    /* XP2 assembly
    0x2435fb0: push   rbx
    0x2435fb1: mov    rbx,rdi
    0x2435fb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435fb9: mov    rdi,rbx
    0x2435fbc: pop    rbx
    0x2435fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435fb0";
}
// XP2 pending 0x2586570
c6::identity::AdjustPlayerCulturalIdentityPressureRadiusFromCapital::AdjustPlayerCulturalIdentityPressureRadiusFromCapital() {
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
    throw "TODO: reconstruct 0x2586570";
}
// XP2 pending 0x23a5ba0
const char * c6::identity::AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeName() {
    /* XP2 assembly
    0x23a5ba0: lea    rax,[rip+0xaf8965]        # 2e9e50c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ddc>
    0x23a5ba7: ret
    */
    throw "TODO: reconstruct 0x23a5ba0";
}
// XP2 pending 0x23a5bb0
void c6::identity::AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5bb0: ret
    */
    throw "TODO: reconstruct 0x23a5bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin
// XP2 pending 0x24362b0
c6::identity::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::~AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin() {
    /* XP2 assembly
    0x24362b0: push   rbx
    0x24362b1: mov    rbx,rdi
    0x24362b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24362b9: mov    rdi,rbx
    0x24362bc: pop    rbx
    0x24362bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24362b0";
}
// XP2 pending 0x258e6a0
c6::identity::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin() {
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
    throw "TODO: reconstruct 0x258e6a0";
}
// XP2 pending 0x23a77a0
const char * c6::identity::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeName() {
    /* XP2 assembly
    0x23a77a0: lea    rax,[rip+0xaf7228]        # 2e9e9cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x929f>
    0x23a77a7: ret
    */
    throw "TODO: reconstruct 0x23a77a0";
}
// XP2 pending 0x23a77b0
void c6::identity::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a77b0: ret
    */
    throw "TODO: reconstruct 0x23a77b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier
// XP2 pending 0x24362f0
c6::identity::AdjustPlayerLoyaltyMartialLawModifier::~AdjustPlayerLoyaltyMartialLawModifier() {
    /* XP2 assembly
    0x24362f0: push   rbx
    0x24362f1: mov    rbx,rdi
    0x24362f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24362f9: mov    rdi,rbx
    0x24362fc: pop    rbx
    0x24362fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24362f0";
}
// XP2 pending 0x258f170
c6::identity::AdjustPlayerLoyaltyMartialLawModifier::AdjustPlayerLoyaltyMartialLawModifier() {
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
    throw "TODO: reconstruct 0x258f170";
}
// XP2 pending 0x23a79b0
const char * c6::identity::AdjustPlayerLoyaltyMartialLawModifier::GetTypeName() {
    /* XP2 assembly
    0x23a79b0: lea    rax,[rip+0xaf70a0]        # 2e9ea57 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9327>
    0x23a79b7: ret
    */
    throw "TODO: reconstruct 0x23a79b0";
}
// XP2 pending 0x23a79c0
void c6::identity::AdjustPlayerLoyaltyMartialLawModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a79c0: ret
    */
    throw "TODO: reconstruct 0x23a79c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPostCombatLoyalty
// XP2 pending 0x2436310
c6::identity::AdjustPlayerPostCombatLoyalty::~AdjustPlayerPostCombatLoyalty() {
    /* XP2 assembly
    0x2436310: push   rbx
    0x2436311: mov    rbx,rdi
    0x2436314: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436319: mov    rdi,rbx
    0x243631c: pop    rbx
    0x243631d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436310";
}
// XP2 pending 0x258f6d0
c6::identity::AdjustPlayerPostCombatLoyalty::AdjustPlayerPostCombatLoyalty() {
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
    throw "TODO: reconstruct 0x258f6d0";
}
// XP2 pending 0x23a7a90
const char * c6::identity::AdjustPlayerPostCombatLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23a7a90: lea    rax,[rip+0xaf6ff2]        # 2e9ea89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9359>
    0x23a7a97: ret
    */
    throw "TODO: reconstruct 0x23a7a90";
}
// XP2 pending 0x23a7aa0
void c6::identity::AdjustPlayerPostCombatLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7aa0: push   r14
    0x23a7aa2: push   rbx
    0x23a7aa3: push   rax
    0x23a7aa4: mov    rbx,rdi
    0x23a7aa7: lea    rsi,[rip+0xaf7004]        # 2e9eab2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9382>
    0x23a7aae: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23a7ab3: mov    rdi,rbx
    0x23a7ab6: call   1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    0x23a7abb: lea    rsi,[rip+0xaf700e]        # 2e9ead0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x93a0>
    0x23a7ac2: mov    rdi,rbx
    0x23a7ac5: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23a7aca: lea    rsi,[rip+0xaf10e5]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a7ad1: mov    rdi,rbx
    0x23a7ad4: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7ad9: lea    rsi,[rip+0xaf7027]        # 2e9eb07 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x93d7>
    0x23a7ae0: mov    rdi,rax
    0x23a7ae3: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7ae8: lea    r14,[rip+0xbd89fd]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a7aef: mov    rdi,rax
    0x23a7af2: mov    rsi,r14
    0x23a7af5: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7afa: xor    esi,esi
    0x23a7afc: mov    rdi,rax
    0x23a7aff: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a7b04: lea    rsi,[rip+0xaf7032]        # 2e9eb3d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x940d>
    0x23a7b0b: mov    rdi,rbx
    0x23a7b0e: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7b13: lea    rsi,[rip+0xaf702f]        # 2e9eb49 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9419>
    0x23a7b1a: mov    rdi,rax
    0x23a7b1d: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7b22: lea    rsi,[rip+0xaf04ba]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a7b29: mov    rdi,rax
    0x23a7b2c: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7b31: lea    rsi,[rip+0xaf5402]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23a7b38: mov    rdi,rax
    0x23a7b3b: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a7b40: lea    rsi,[rip+0xaf7062]        # 2e9eba9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9479>
    0x23a7b47: mov    rdi,rbx
    0x23a7b4a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7b4f: lea    rsi,[rip+0xaf7067]        # 2e9ebbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x948d>
    0x23a7b56: mov    rdi,rax
    0x23a7b59: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7b5e: mov    rdi,rax
    0x23a7b61: mov    rsi,r14
    0x23a7b64: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7b69: xor    esi,esi
    0x23a7b6b: mov    rdi,rax
    0x23a7b6e: add    rsp,0x8
    0x23a7b72: pop    rbx
    0x23a7b73: pop    r14
    0x23a7b75: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23a7aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPostPillageLoyalty
// XP2 pending 0x2436330
c6::identity::AdjustPlayerPostPillageLoyalty::~AdjustPlayerPostPillageLoyalty() {
    /* XP2 assembly
    0x2436330: push   rbx
    0x2436331: mov    rbx,rdi
    0x2436334: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436339: mov    rdi,rbx
    0x243633c: pop    rbx
    0x243633d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436330";
}
// XP2 pending 0x258fc30
c6::identity::AdjustPlayerPostPillageLoyalty::AdjustPlayerPostPillageLoyalty() {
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
    throw "TODO: reconstruct 0x258fc30";
}
// XP2 pending 0x23a7d20
const char * c6::identity::AdjustPlayerPostPillageLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23a7d20: lea    rax,[rip+0xaf6ed0]        # 2e9ebf7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x94c7>
    0x23a7d27: ret
    */
    throw "TODO: reconstruct 0x23a7d20";
}
// XP2 pending 0x23a7d30
void c6::identity::AdjustPlayerPostPillageLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7d30: push   rbx
    0x23a7d31: mov    rbx,rdi
    0x23a7d34: lea    rsi,[rip+0xaf6ee6]        # 2e9ec21 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x94f1>
    0x23a7d3b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23a7d40: mov    rdi,rbx
    0x23a7d43: call   1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    0x23a7d48: lea    rsi,[rip+0xaf6ef1]        # 2e9ec40 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9510>
    0x23a7d4f: mov    rdi,rbx
    0x23a7d52: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23a7d57: lea    rsi,[rip+0xaf0e58]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a7d5e: mov    rdi,rbx
    0x23a7d61: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7d66: lea    rsi,[rip+0xaf6d9a]        # 2e9eb07 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x93d7>
    0x23a7d6d: mov    rdi,rax
    0x23a7d70: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7d75: lea    rsi,[rip+0xbd8770]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a7d7c: mov    rdi,rax
    0x23a7d7f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7d84: xor    esi,esi
    0x23a7d86: mov    rdi,rax
    0x23a7d89: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a7d8e: lea    rsi,[rip+0xaf6da8]        # 2e9eb3d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x940d>
    0x23a7d95: mov    rdi,rbx
    0x23a7d98: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7d9d: lea    rsi,[rip+0xaf6da5]        # 2e9eb49 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9419>
    0x23a7da4: mov    rdi,rax
    0x23a7da7: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7dac: lea    rsi,[rip+0xaf0230]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a7db3: mov    rdi,rax
    0x23a7db6: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7dbb: lea    rsi,[rip+0xaf5178]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23a7dc2: mov    rdi,rax
    0x23a7dc5: pop    rbx
    0x23a7dc6: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23a7d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier
// XP2 pending 0x2438040
c6::identity::AdjustPlayerSkipFreeCityStepModifier::~AdjustPlayerSkipFreeCityStepModifier() {
    /* XP2 assembly
    0x2438040: push   rbx
    0x2438041: mov    rbx,rdi
    0x2438044: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438049: mov    rdi,rbx
    0x243804c: pop    rbx
    0x243804d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438040";
}
// XP2 pending 0x26051a0
c6::identity::AdjustPlayerSkipFreeCityStepModifier::AdjustPlayerSkipFreeCityStepModifier() {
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
    throw "TODO: reconstruct 0x26051a0";
}
// XP2 pending 0x23d5030
const char * c6::identity::AdjustPlayerSkipFreeCityStepModifier::GetTypeName() {
    /* XP2 assembly
    0x23d5030: lea    rax,[rip+0xace492]        # 2ea34c9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd99>
    0x23d5037: ret
    */
    throw "TODO: reconstruct 0x23d5030";
}
// XP2 pending 0x23d5040
void c6::identity::AdjustPlayerSkipFreeCityStepModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5040: ret
    */
    throw "TODO: reconstruct 0x23d5040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityLoyalty
// XP2 pending 0x2436d30
c6::identity::GrantCityLoyalty::~GrantCityLoyalty() {
    /* XP2 assembly
    0x2436d30: push   rbx
    0x2436d31: mov    rbx,rdi
    0x2436d34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436d39: mov    rdi,rbx
    0x2436d3c: pop    rbx
    0x2436d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436d30";
}
// XP2 pending 0x25a0f40
c6::identity::GrantCityLoyalty::GrantCityLoyalty() {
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
    throw "TODO: reconstruct 0x25a0f40";
}
// XP2 pending 0x23ae0e0
const char * c6::identity::GrantCityLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23ae0e0: lea    rax,[rip+0xaf13e9]        # 2e9f4d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9da0>
    0x23ae0e7: ret
    */
    throw "TODO: reconstruct 0x23ae0e0";
}
// XP2 pending 0x23ae0f0
void c6::identity::GrantCityLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ae0f0: ret
    */
    throw "TODO: reconstruct 0x23ae0f0";
}
#endif // XP2 scaffold
