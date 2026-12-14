#pragma once

#include "c6/identity/identity.hpp"

namespace c6::identity {

void ChangeCountAlwaysLoyalFlags(CulturalIdentity&, const Context&, Int delta);

// The host resolves numeric effect arguments into signed Q8 before Initialize.
struct AdjustPlayerCulturalIdentityPressureRadiusFromCapital {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

};

struct AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

};

struct AdjustPlayerLoyaltyMartialLawModifier {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

};

struct AdjustPlayerPostCombatLoyalty {
    Int amount = 0;
    bool affect_local = true;
    Int additional_golden_age = 0;
    bool Initialize(Int value_q8 = 0, bool local = true, Int golden_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

};

struct AdjustPlayerPostPillageLoyalty {
    Int amount = 0;
    bool affect_local = true;
    bool Initialize(Int value_q8 = 0, bool local = true);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

};

struct AdjustPlayerSkipFreeCityStepModifier {
    bool skip = false;
    bool Initialize(bool value = false);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

};

struct AdjustPlayerAlwaysLoyalCoastalHomeContinent {
    bool Initialize();
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

};

struct AdjustIdentityPerTurnFromNearbyGreatWorks {
    Int amount_q8 = 0;
    bool domestic = false, foreign = false;
    bool Initialize(Int value_q8 = 0, bool domestic_cities = false, bool foreign_cities = false);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

};

struct AdjustIdentityPerTurnFromNearbyWonders {
    Int amount_q8 = 0;
    bool domestic = false, foreign = false;
    bool Initialize(Int value_q8 = 0, bool domestic_cities = false, bool foreign_cities = false);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

};

struct AdjustCityAlwaysLoyal {
    bool always_loyal = false;
    bool Initialize(bool value = false);
    bool Apply(CulturalIdentity& city, const Context& w) const;
    bool Remove(CulturalIdentity& city, const Context& w) const;

};

struct AdjustCityIdentityPerCitizen {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

};

struct AdjustCityIdentityPerTurn {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city, const Context& w) const;
    bool Remove(CulturalIdentity& city, const Context& w) const;
    bool SupportsRemove() const;

};

struct AdjustCityIdentityPressure {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

};

struct AdjustCityIdentityPressureFromAges {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

};

struct AdjustLoyaltyFromGreatWorksCitizenModifier {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

};

struct GrantCityLoyalty {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city, const Context& w) const;
    bool Remove(CulturalIdentity&) const;
    bool SupportsRemove() const;

};

}  // namespace c6::identity
