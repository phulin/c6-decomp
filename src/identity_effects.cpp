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
    throw "TODO: reconstruct 0x24359f0";
}
// XP2 pending 0x2577cb0
c6::identity::AdjustCityAlwaysLoyal::AdjustCityAlwaysLoyal() {
    throw "TODO: reconstruct 0x2577cb0";
}
// XP2 pending 0x23a28e0
const char * c6::identity::AdjustCityAlwaysLoyal::GetTypeName() {
    throw "TODO: reconstruct 0x23a28e0";
}
// XP2 pending 0x23a28f0
void c6::identity::AdjustCityAlwaysLoyal::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a28f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPerCitizen
// XP2 pending 0x2435af0
c6::identity::AdjustCityIdentityPerCitizen::~AdjustCityIdentityPerCitizen() {
    throw "TODO: reconstruct 0x2435af0";
}
// XP2 pending 0x257a7e0
c6::identity::AdjustCityIdentityPerCitizen::AdjustCityIdentityPerCitizen() {
    throw "TODO: reconstruct 0x257a7e0";
}
// XP2 pending 0x23a2ff0
const char * c6::identity::AdjustCityIdentityPerCitizen::GetTypeName() {
    throw "TODO: reconstruct 0x23a2ff0";
}
// XP2 pending 0x23a3000
void c6::identity::AdjustCityIdentityPerCitizen::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPerTurn
// XP2 pending 0x2435b10
c6::identity::AdjustCityIdentityPerTurn::~AdjustCityIdentityPerTurn() {
    throw "TODO: reconstruct 0x2435b10";
}
// XP2 pending 0x257ad50
c6::identity::AdjustCityIdentityPerTurn::AdjustCityIdentityPerTurn() {
    throw "TODO: reconstruct 0x257ad50";
}
// XP2 pending 0x23a3120
const char * c6::identity::AdjustCityIdentityPerTurn::GetTypeName() {
    throw "TODO: reconstruct 0x23a3120";
}
// XP2 pending 0x23a3130
void c6::identity::AdjustCityIdentityPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPressure
// XP2 pending 0x2435b30
c6::identity::AdjustCityIdentityPressure::~AdjustCityIdentityPressure() {
    throw "TODO: reconstruct 0x2435b30";
}
// XP2 pending 0x257b2b0
c6::identity::AdjustCityIdentityPressure::AdjustCityIdentityPressure() {
    throw "TODO: reconstruct 0x257b2b0";
}
// XP2 pending 0x23a3250
const char * c6::identity::AdjustCityIdentityPressure::GetTypeName() {
    throw "TODO: reconstruct 0x23a3250";
}
// XP2 pending 0x23a3260
void c6::identity::AdjustCityIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPressureFromAges
// XP2 pending 0x2435b50
c6::identity::AdjustCityIdentityPressureFromAges::~AdjustCityIdentityPressureFromAges() {
    throw "TODO: reconstruct 0x2435b50";
}
// XP2 pending 0x257b810
c6::identity::AdjustCityIdentityPressureFromAges::AdjustCityIdentityPressureFromAges() {
    throw "TODO: reconstruct 0x257b810";
}
// XP2 pending 0x23a3370
const char * c6::identity::AdjustCityIdentityPressureFromAges::GetTypeName() {
    throw "TODO: reconstruct 0x23a3370";
}
// XP2 pending 0x23a3380
void c6::identity::AdjustCityIdentityPressureFromAges::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks
// XP2 pending 0x2437ac0
c6::identity::AdjustIdentityPerTurnFromNearbyGreatWorks::~AdjustIdentityPerTurnFromNearbyGreatWorks() {
    throw "TODO: reconstruct 0x2437ac0";
}
// XP2 pending 0x25f68c0
c6::identity::AdjustIdentityPerTurnFromNearbyGreatWorks::AdjustIdentityPerTurnFromNearbyGreatWorks() {
    throw "TODO: reconstruct 0x25f68c0";
}
// XP2 pending 0x23d16f0
const char * c6::identity::AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeName() {
    throw "TODO: reconstruct 0x23d16f0";
}
// XP2 pending 0x23d1700
void c6::identity::AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d1700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders
// XP2 pending 0x2437ae0
c6::identity::AdjustIdentityPerTurnFromNearbyWonders::~AdjustIdentityPerTurnFromNearbyWonders() {
    throw "TODO: reconstruct 0x2437ae0";
}
// XP2 pending 0x25f6e60
c6::identity::AdjustIdentityPerTurnFromNearbyWonders::AdjustIdentityPerTurnFromNearbyWonders() {
    throw "TODO: reconstruct 0x25f6e60";
}
// XP2 pending 0x23d18f0
const char * c6::identity::AdjustIdentityPerTurnFromNearbyWonders::GetTypeName() {
    throw "TODO: reconstruct 0x23d18f0";
}
// XP2 pending 0x23d1900
void c6::identity::AdjustIdentityPerTurnFromNearbyWonders::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d1900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier
// XP2 pending 0x2437b40
c6::identity::AdjustLoyaltyFromGreatWorksCitizenModifier::~AdjustLoyaltyFromGreatWorksCitizenModifier() {
    throw "TODO: reconstruct 0x2437b40";
}
// XP2 pending 0x25f7e90
c6::identity::AdjustLoyaltyFromGreatWorksCitizenModifier::AdjustLoyaltyFromGreatWorksCitizenModifier() {
    throw "TODO: reconstruct 0x25f7e90";
}
// XP2 pending 0x23d1ce0
const char * c6::identity::AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23d1ce0";
}
// XP2 pending 0x23d1cf0
void c6::identity::AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d1cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent
// XP2 pending 0x2437c40
c6::identity::AdjustPlayerAlwaysLoyalCoastalHomeContinent::~AdjustPlayerAlwaysLoyalCoastalHomeContinent() {
    throw "TODO: reconstruct 0x2437c40";
}
// XP2 pending 0x25fa970
c6::identity::AdjustPlayerAlwaysLoyalCoastalHomeContinent::AdjustPlayerAlwaysLoyalCoastalHomeContinent() {
    throw "TODO: reconstruct 0x25fa970";
}
// XP2 pending 0x23d26b0
const char * c6::identity::AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeName() {
    throw "TODO: reconstruct 0x23d26b0";
}
// XP2 pending 0x23d26c0
void c6::identity::AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d26c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital
// XP2 pending 0x2435fb0
c6::identity::AdjustPlayerCulturalIdentityPressureRadiusFromCapital::~AdjustPlayerCulturalIdentityPressureRadiusFromCapital() {
    throw "TODO: reconstruct 0x2435fb0";
}
// XP2 pending 0x2586570
c6::identity::AdjustPlayerCulturalIdentityPressureRadiusFromCapital::AdjustPlayerCulturalIdentityPressureRadiusFromCapital() {
    throw "TODO: reconstruct 0x2586570";
}
// XP2 pending 0x23a5ba0
const char * c6::identity::AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeName() {
    throw "TODO: reconstruct 0x23a5ba0";
}
// XP2 pending 0x23a5bb0
void c6::identity::AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a5bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin
// XP2 pending 0x24362b0
c6::identity::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::~AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin() {
    throw "TODO: reconstruct 0x24362b0";
}
// XP2 pending 0x258e6a0
c6::identity::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin() {
    throw "TODO: reconstruct 0x258e6a0";
}
// XP2 pending 0x23a77a0
const char * c6::identity::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeName() {
    throw "TODO: reconstruct 0x23a77a0";
}
// XP2 pending 0x23a77b0
void c6::identity::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a77b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier
// XP2 pending 0x24362f0
c6::identity::AdjustPlayerLoyaltyMartialLawModifier::~AdjustPlayerLoyaltyMartialLawModifier() {
    throw "TODO: reconstruct 0x24362f0";
}
// XP2 pending 0x258f170
c6::identity::AdjustPlayerLoyaltyMartialLawModifier::AdjustPlayerLoyaltyMartialLawModifier() {
    throw "TODO: reconstruct 0x258f170";
}
// XP2 pending 0x23a79b0
const char * c6::identity::AdjustPlayerLoyaltyMartialLawModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a79b0";
}
// XP2 pending 0x23a79c0
void c6::identity::AdjustPlayerLoyaltyMartialLawModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a79c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPostCombatLoyalty
// XP2 pending 0x2436310
c6::identity::AdjustPlayerPostCombatLoyalty::~AdjustPlayerPostCombatLoyalty() {
    throw "TODO: reconstruct 0x2436310";
}
// XP2 pending 0x258f6d0
c6::identity::AdjustPlayerPostCombatLoyalty::AdjustPlayerPostCombatLoyalty() {
    throw "TODO: reconstruct 0x258f6d0";
}
// XP2 pending 0x23a7a90
const char * c6::identity::AdjustPlayerPostCombatLoyalty::GetTypeName() {
    throw "TODO: reconstruct 0x23a7a90";
}
// XP2 pending 0x23a7aa0
void c6::identity::AdjustPlayerPostCombatLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a7aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPostPillageLoyalty
// XP2 pending 0x2436330
c6::identity::AdjustPlayerPostPillageLoyalty::~AdjustPlayerPostPillageLoyalty() {
    throw "TODO: reconstruct 0x2436330";
}
// XP2 pending 0x258fc30
c6::identity::AdjustPlayerPostPillageLoyalty::AdjustPlayerPostPillageLoyalty() {
    throw "TODO: reconstruct 0x258fc30";
}
// XP2 pending 0x23a7d20
const char * c6::identity::AdjustPlayerPostPillageLoyalty::GetTypeName() {
    throw "TODO: reconstruct 0x23a7d20";
}
// XP2 pending 0x23a7d30
void c6::identity::AdjustPlayerPostPillageLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a7d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier
// XP2 pending 0x2438040
c6::identity::AdjustPlayerSkipFreeCityStepModifier::~AdjustPlayerSkipFreeCityStepModifier() {
    throw "TODO: reconstruct 0x2438040";
}
// XP2 pending 0x26051a0
c6::identity::AdjustPlayerSkipFreeCityStepModifier::AdjustPlayerSkipFreeCityStepModifier() {
    throw "TODO: reconstruct 0x26051a0";
}
// XP2 pending 0x23d5030
const char * c6::identity::AdjustPlayerSkipFreeCityStepModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23d5030";
}
// XP2 pending 0x23d5040
void c6::identity::AdjustPlayerSkipFreeCityStepModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d5040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityLoyalty
// XP2 pending 0x2436d30
c6::identity::GrantCityLoyalty::~GrantCityLoyalty() {
    throw "TODO: reconstruct 0x2436d30";
}
// XP2 pending 0x25a0f40
c6::identity::GrantCityLoyalty::GrantCityLoyalty() {
    throw "TODO: reconstruct 0x25a0f40";
}
// XP2 pending 0x23ae0e0
const char * c6::identity::GrantCityLoyalty::GetTypeName() {
    throw "TODO: reconstruct 0x23ae0e0";
}
// XP2 pending 0x23ae0f0
void c6::identity::GrantCityLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ae0f0";
}
#endif // XP2 scaffold
