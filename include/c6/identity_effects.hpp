#pragma once

#include "c6/identity.hpp"

namespace c6::identity {

void ChangeCountAlwaysLoyalFlags(CulturalIdentity&, const Context&, Int delta);

// The host resolves numeric effect arguments into signed Q8 before Initialize.
struct AdjustPlayerCulturalIdentityPressureRadiusFromCapital {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital
public:
    // XP2 declaration 0x2435fb0
    virtual ~AdjustPlayerCulturalIdentityPressureRadiusFromCapital();  // virtual slot 0
    // XP2 declaration 0x2586570
    AdjustPlayerCulturalIdentityPressureRadiusFromCapital();
    // XP2 declaration 0x23a5ba0
    static const char * GetTypeName();
    // XP2 declaration 0x23a5bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin
public:
    // XP2 declaration 0x24362b0
    virtual ~AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin();  // virtual slot 0
    // XP2 declaration 0x258e6a0
    AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin();
    // XP2 declaration 0x23a77a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a77b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerLoyaltyMartialLawModifier {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier
public:
    // XP2 declaration 0x24362f0
    virtual ~AdjustPlayerLoyaltyMartialLawModifier();  // virtual slot 0
    // XP2 declaration 0x258f170
    AdjustPlayerLoyaltyMartialLawModifier();
    // XP2 declaration 0x23a79b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a79c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerPostCombatLoyalty {
    Int amount = 0;
    bool affect_local = true;
    Int additional_golden_age = 0;
    bool Initialize(Int value_q8 = 0, bool local = true, Int golden_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPostCombatLoyalty
public:
    // XP2 declaration 0x2436310
    virtual ~AdjustPlayerPostCombatLoyalty();  // virtual slot 0
    // XP2 declaration 0x258f6d0
    AdjustPlayerPostCombatLoyalty();
    // XP2 declaration 0x23a7a90
    static const char * GetTypeName();
    // XP2 declaration 0x23a7aa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerPostPillageLoyalty {
    Int amount = 0;
    bool affect_local = true;
    bool Initialize(Int value_q8 = 0, bool local = true);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerPostPillageLoyalty
public:
    // XP2 declaration 0x2436330
    virtual ~AdjustPlayerPostPillageLoyalty();  // virtual slot 0
    // XP2 declaration 0x258fc30
    AdjustPlayerPostPillageLoyalty();
    // XP2 declaration 0x23a7d20
    static const char * GetTypeName();
    // XP2 declaration 0x23a7d30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerSkipFreeCityStepModifier {
    bool skip = false;
    bool Initialize(bool value = false);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier
public:
    // XP2 declaration 0x2438040
    virtual ~AdjustPlayerSkipFreeCityStepModifier();  // virtual slot 0
    // XP2 declaration 0x26051a0
    AdjustPlayerSkipFreeCityStepModifier();
    // XP2 declaration 0x23d5030
    static const char * GetTypeName();
    // XP2 declaration 0x23d5040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerAlwaysLoyalCoastalHomeContinent {
    bool Initialize();
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent
public:
    // XP2 declaration 0x2437c40
    virtual ~AdjustPlayerAlwaysLoyalCoastalHomeContinent();  // virtual slot 0
    // XP2 declaration 0x25fa970
    AdjustPlayerAlwaysLoyalCoastalHomeContinent();
    // XP2 declaration 0x23d26b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d26c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustIdentityPerTurnFromNearbyGreatWorks {
    Int amount_q8 = 0;
    bool domestic = false, foreign = false;
    bool Initialize(Int value_q8 = 0, bool domestic_cities = false, bool foreign_cities = false);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks
public:
    // XP2 declaration 0x2437ac0
    virtual ~AdjustIdentityPerTurnFromNearbyGreatWorks();  // virtual slot 0
    // XP2 declaration 0x25f68c0
    AdjustIdentityPerTurnFromNearbyGreatWorks();
    // XP2 declaration 0x23d16f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustIdentityPerTurnFromNearbyWonders {
    Int amount_q8 = 0;
    bool domestic = false, foreign = false;
    bool Initialize(Int value_q8 = 0, bool domestic_cities = false, bool foreign_cities = false);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders
public:
    // XP2 declaration 0x2437ae0
    virtual ~AdjustIdentityPerTurnFromNearbyWonders();  // virtual slot 0
    // XP2 declaration 0x25f6e60
    AdjustIdentityPerTurnFromNearbyWonders();
    // XP2 declaration 0x23d18f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityAlwaysLoyal {
    bool always_loyal = false;
    bool Initialize(bool value = false);
    bool Apply(CulturalIdentity& city, const Context& w) const;
    bool Remove(CulturalIdentity& city, const Context& w) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAlwaysLoyal
public:
    // XP2 declaration 0x24359f0
    virtual ~AdjustCityAlwaysLoyal();  // virtual slot 0
    // XP2 declaration 0x2577cb0
    AdjustCityAlwaysLoyal();
    // XP2 declaration 0x23a28e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a28f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityIdentityPerCitizen {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPerCitizen
public:
    // XP2 declaration 0x2435af0
    virtual ~AdjustCityIdentityPerCitizen();  // virtual slot 0
    // XP2 declaration 0x257a7e0
    AdjustCityIdentityPerCitizen();
    // XP2 declaration 0x23a2ff0
    static const char * GetTypeName();
    // XP2 declaration 0x23a3000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityIdentityPerTurn {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city, const Context& w) const;
    bool Remove(CulturalIdentity& city, const Context& w) const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPerTurn
public:
    // XP2 declaration 0x2435b10
    virtual ~AdjustCityIdentityPerTurn();  // virtual slot 0
    // XP2 declaration 0x257ad50
    AdjustCityIdentityPerTurn();
    // XP2 declaration 0x23a3120
    static const char * GetTypeName();
    // XP2 declaration 0x23a3130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityIdentityPressure {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPressure
public:
    // XP2 declaration 0x2435b30
    virtual ~AdjustCityIdentityPressure();  // virtual slot 0
    // XP2 declaration 0x257b2b0
    AdjustCityIdentityPressure();
    // XP2 declaration 0x23a3250
    static const char * GetTypeName();
    // XP2 declaration 0x23a3260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityIdentityPressureFromAges {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIdentityPressureFromAges
public:
    // XP2 declaration 0x2435b50
    virtual ~AdjustCityIdentityPressureFromAges();  // virtual slot 0
    // XP2 declaration 0x257b810
    AdjustCityIdentityPressureFromAges();
    // XP2 declaration 0x23a3370
    static const char * GetTypeName();
    // XP2 declaration 0x23a3380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustLoyaltyFromGreatWorksCitizenModifier {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier
public:
    // XP2 declaration 0x2437b40
    virtual ~AdjustLoyaltyFromGreatWorksCitizenModifier();  // virtual slot 0
    // XP2 declaration 0x25f7e90
    AdjustLoyaltyFromGreatWorksCitizenModifier();
    // XP2 declaration 0x23d1ce0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1cf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantCityLoyalty {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city, const Context& w) const;
    bool Remove(CulturalIdentity&) const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityLoyalty
public:
    // XP2 declaration 0x2436d30
    virtual ~GrantCityLoyalty();  // virtual slot 0
    // XP2 declaration 0x25a0f40
    GrantCityLoyalty();
    // XP2 declaration 0x23ae0e0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

}  // namespace c6::identity
