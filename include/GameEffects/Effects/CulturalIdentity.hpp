#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/CulturalIdentity.hpp"

namespace Simulation::Identity {

void ChangeCountAlwaysLoyalFlags(GameCore::City::CulturalIdentity&, const Context&, Int delta);

}

namespace GameEffects::Effects {

// The host resolves numeric effect arguments into signed Q8 before Initialize.
// Linux XP2 RVA 0x2435fb0
struct AdjustPlayerCulturalIdentityPressureRadiusFromCapital {
    Simulation::Identity::Int amount = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0);
    bool Apply(GameCore::Player::CulturalIdentity& player) const;
    bool Remove(GameCore::Player::CulturalIdentity& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2586570
    static void Construct();
};

// Linux XP2 RVA 0x24362b0
struct AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin {
    Simulation::Identity::Int amount_q8 = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0);
    bool Apply(GameCore::Player::CulturalIdentity& player) const;
    bool Remove(GameCore::Player::CulturalIdentity& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258e6a0
    static void Construct();
};

// Linux XP2 RVA 0x24362f0
struct AdjustPlayerLoyaltyMartialLawModifier {
    Simulation::Identity::Int amount = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0);
    bool Apply(GameCore::Player::CulturalIdentity& player) const;
    bool Remove(GameCore::Player::CulturalIdentity& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258f170
    static void Construct();
};

// Linux XP2 RVA 0x2436310
struct AdjustPlayerPostCombatLoyalty {
    Simulation::Identity::Int amount = 0;
    bool affect_local = true;
    Simulation::Identity::Int additional_golden_age = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0, bool local = true, Simulation::Identity::Int golden_q8 = 0);
    bool Apply(GameCore::Player::CulturalIdentity& player) const;
    bool Remove(GameCore::Player::CulturalIdentity& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258f6d0
    static void Construct();
};

// Linux XP2 RVA 0x2436330
struct AdjustPlayerPostPillageLoyalty {
    Simulation::Identity::Int amount = 0;
    bool affect_local = true;
    bool Initialize(Simulation::Identity::Int value_q8 = 0, bool local = true);
    bool Apply(GameCore::Player::CulturalIdentity& player) const;
    bool Remove(GameCore::Player::CulturalIdentity& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258fc30
    static void Construct();
};

// Linux XP2 RVA 0x2438040
struct AdjustPlayerSkipFreeCityStepModifier {
    bool skip = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Player::CulturalIdentity& player) const;
    bool Remove(GameCore::Player::CulturalIdentity& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26051a0
    static void Construct();
};

// Linux XP2 RVA 0x2437c40
struct AdjustPlayerAlwaysLoyalCoastalHomeContinent {
    bool Initialize();
    bool Apply(GameCore::Player::CulturalIdentity& player) const;
    bool Remove(GameCore::Player::CulturalIdentity& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fa970
    static void Construct();
};

// Linux XP2 RVA 0x2437ac0
struct AdjustIdentityPerTurnFromNearbyGreatWorks {
    Simulation::Identity::Int amount_q8 = 0;
    bool domestic = false, foreign = false;
    bool Initialize(Simulation::Identity::Int value_q8 = 0, bool domestic_cities = false, bool foreign_cities = false);
    bool Apply(GameCore::Player::CulturalIdentity& player) const;
    bool Remove(GameCore::Player::CulturalIdentity& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f68c0
    static void Construct();
};

// Linux XP2 RVA 0x2437ae0
struct AdjustIdentityPerTurnFromNearbyWonders {
    Simulation::Identity::Int amount_q8 = 0;
    bool domestic = false, foreign = false;
    bool Initialize(Simulation::Identity::Int value_q8 = 0, bool domestic_cities = false, bool foreign_cities = false);
    bool Apply(GameCore::Player::CulturalIdentity& player) const;
    bool Remove(GameCore::Player::CulturalIdentity& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f6e60
    static void Construct();
};

// Linux XP2 RVA 0x24359f0
struct AdjustCityAlwaysLoyal {
    bool always_loyal = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const;
    bool Remove(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2577cb0
    static void Construct();
};

// Linux XP2 RVA 0x2435af0
struct AdjustCityIdentityPerCitizen {
    Simulation::Identity::Int amount_q8 = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0);
    bool Apply(GameCore::City::CulturalIdentity& city) const;
    bool Remove(GameCore::City::CulturalIdentity& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257a7e0
    static void Construct();
};

// Linux XP2 RVA 0x2435b10
struct AdjustCityIdentityPerTurn {
    Simulation::Identity::Int amount = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0);
    bool Apply(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const;
    bool Remove(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257ad50
    static void Construct();
};

// Linux XP2 RVA 0x2435b30
struct AdjustCityIdentityPressure {
    Simulation::Identity::Int amount = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0);
    bool Apply(GameCore::City::CulturalIdentity& city) const;
    bool Remove(GameCore::City::CulturalIdentity& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257b2b0
    static void Construct();
};

// Linux XP2 RVA 0x2435b50
struct AdjustCityIdentityPressureFromAges {
    Simulation::Identity::Int amount = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0);
    bool Apply(GameCore::City::CulturalIdentity& city) const;
    bool Remove(GameCore::City::CulturalIdentity& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257b810
    static void Construct();
};

// Linux XP2 RVA 0x2437b40
struct AdjustLoyaltyFromGreatWorksCitizenModifier {
    Simulation::Identity::Int amount = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0);
    bool Apply(GameCore::City::CulturalIdentity& city) const;
    bool Remove(GameCore::City::CulturalIdentity& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f7e90
    static void Construct();
};

// Linux XP2 RVA 0x2436d30
struct GrantCityLoyalty {
    Simulation::Identity::Int amount_q8 = 0;
    bool Initialize(Simulation::Identity::Int value_q8 = 0);
    bool Apply(GameCore::City::CulturalIdentity& city, const Simulation::Identity::Context& w) const;
    bool Remove(GameCore::City::CulturalIdentity&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a0f40
    static void Construct();
};

} // namespace GameEffects::Effects
