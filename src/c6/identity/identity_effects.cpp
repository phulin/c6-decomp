#include "c6/identity/identity_effects.hpp"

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
