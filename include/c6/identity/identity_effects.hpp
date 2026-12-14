#pragma once

#include "xp2/types.hpp"

#include "c6/identity/identity.hpp"

namespace c6::identity {

void ChangeCountAlwaysLoyalFlags(CulturalIdentity&, const Context&, Int delta);

// The host resolves numeric effect arguments into signed Q8 before Initialize.
struct AdjustPlayerCulturalIdentityPressureRadiusFromCapital {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

public:
    // XP2 declaration 0x23a5ba0
    static const char * GetTypeName();
    // XP2 declaration 0x23a5bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435fb0
    void Destruct();
    // XP2 declaration 0x2586570
    static void Construct();
};

struct AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

public:
    // XP2 declaration 0x23a77a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a77b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24362b0
    void Destruct();
    // XP2 declaration 0x258e6a0
    static void Construct();
};

struct AdjustPlayerLoyaltyMartialLawModifier {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

public:
    // XP2 declaration 0x23a79b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a79c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24362f0
    void Destruct();
    // XP2 declaration 0x258f170
    static void Construct();
};

struct AdjustPlayerPostCombatLoyalty {
    Int amount = 0;
    bool affect_local = true;
    Int additional_golden_age = 0;
    bool Initialize(Int value_q8 = 0, bool local = true, Int golden_q8 = 0);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

public:
    // XP2 declaration 0x23a7a90
    static const char * GetTypeName();
    // XP2 declaration 0x23a7aa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436310
    void Destruct();
    // XP2 declaration 0x258f6d0
    static void Construct();
};

struct AdjustPlayerPostPillageLoyalty {
    Int amount = 0;
    bool affect_local = true;
    bool Initialize(Int value_q8 = 0, bool local = true);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

public:
    // XP2 declaration 0x23a7d20
    static const char * GetTypeName();
    // XP2 declaration 0x23a7d30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436330
    void Destruct();
    // XP2 declaration 0x258fc30
    static void Construct();
};

struct AdjustPlayerSkipFreeCityStepModifier {
    bool skip = false;
    bool Initialize(bool value = false);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

public:
    // XP2 declaration 0x23d5030
    static const char * GetTypeName();
    // XP2 declaration 0x23d5040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438040
    void Destruct();
    // XP2 declaration 0x26051a0
    static void Construct();
};

struct AdjustPlayerAlwaysLoyalCoastalHomeContinent {
    bool Initialize();
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

public:
    // XP2 declaration 0x23d26b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d26c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437c40
    void Destruct();
    // XP2 declaration 0x25fa970
    static void Construct();
};

struct AdjustIdentityPerTurnFromNearbyGreatWorks {
    Int amount_q8 = 0;
    bool domestic = false, foreign = false;
    bool Initialize(Int value_q8 = 0, bool domestic_cities = false, bool foreign_cities = false);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

public:
    // XP2 declaration 0x23d16f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ac0
    void Destruct();
    // XP2 declaration 0x25f68c0
    static void Construct();
};

struct AdjustIdentityPerTurnFromNearbyWonders {
    Int amount_q8 = 0;
    bool domestic = false, foreign = false;
    bool Initialize(Int value_q8 = 0, bool domestic_cities = false, bool foreign_cities = false);
    bool Apply(Player& player) const;
    bool Remove(Player& player) const;

public:
    // XP2 declaration 0x23d18f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ae0
    void Destruct();
    // XP2 declaration 0x25f6e60
    static void Construct();
};

struct AdjustCityAlwaysLoyal {
    bool always_loyal = false;
    bool Initialize(bool value = false);
    bool Apply(CulturalIdentity& city, const Context& w) const;
    bool Remove(CulturalIdentity& city, const Context& w) const;

public:
    // XP2 declaration 0x23a28e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a28f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24359f0
    void Destruct();
    // XP2 declaration 0x2577cb0
    static void Construct();
};

struct AdjustCityIdentityPerCitizen {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

public:
    // XP2 declaration 0x23a2ff0
    static const char * GetTypeName();
    // XP2 declaration 0x23a3000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435af0
    void Destruct();
    // XP2 declaration 0x257a7e0
    static void Construct();
};

struct AdjustCityIdentityPerTurn {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city, const Context& w) const;
    bool Remove(CulturalIdentity& city, const Context& w) const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x23a3120
    static const char * GetTypeName();
    // XP2 declaration 0x23a3130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435b10
    void Destruct();
    // XP2 declaration 0x257ad50
    static void Construct();
};

struct AdjustCityIdentityPressure {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

public:
    // XP2 declaration 0x23a3250
    static const char * GetTypeName();
    // XP2 declaration 0x23a3260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435b30
    void Destruct();
    // XP2 declaration 0x257b2b0
    static void Construct();
};

struct AdjustCityIdentityPressureFromAges {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

public:
    // XP2 declaration 0x23a3370
    static const char * GetTypeName();
    // XP2 declaration 0x23a3380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435b50
    void Destruct();
    // XP2 declaration 0x257b810
    static void Construct();
};

struct AdjustLoyaltyFromGreatWorksCitizenModifier {
    Int amount = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city) const;
    bool Remove(CulturalIdentity& city) const;

public:
    // XP2 declaration 0x23d1ce0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1cf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437b40
    void Destruct();
    // XP2 declaration 0x25f7e90
    static void Construct();
};

struct GrantCityLoyalty {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(CulturalIdentity& city, const Context& w) const;
    bool Remove(CulturalIdentity&) const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x23ae0e0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436d30
    void Destruct();
    // XP2 declaration 0x25a0f40
    static void Construct();
};

}  // namespace c6::identity
