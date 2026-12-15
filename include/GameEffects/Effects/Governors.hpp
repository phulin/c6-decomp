#pragma once

#include "GameEffects/Effects/CityEffect.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

#include <cstdint>
#include <optional>

namespace GameCore::Player { struct Governors; }
namespace GameCore::Governor { struct Instance; }
namespace Simulation::Governors { using Int = std::int32_t; struct Site; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435cb0
struct AdjustCityYieldModifierPerGovernorTitle {
    Simulation::Governors::Int yield = -1, amount_q8 = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> yield_type, std::optional<Simulation::Governors::Int> amount);
    bool Apply(GameCore::Player::Governors&, Simulation::Governors::Site&) const;
    bool Remove(GameCore::Player::Governors&, Simulation::Governors::Site&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257f360
    static void Construct();
};

// Linux XP2 RVA 0x2435a10 0x2578210
struct AdjustCityAmenitiesFromGovernors : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2435e90
struct AdjustGovernorIdentityPressure {
    Simulation::Governors::Int amount;
    bool domestic = false, foreign = false, once_per_city = false;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8, std::optional<bool> domestic_cities,
                    std::optional<bool> foreign_cities, std::optional<bool> once);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25834d0
    static void Construct();
};

// Linux XP2 RVA 0x2436ce0
struct GovernorAdjustIdentityPerTitle {
    Simulation::Governors::Int amount;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a0450
    static void Construct();
};

// Linux XP2 RVA 0x2437b00
struct AdjustIgnoreIdentityPressure {
    bool enabled;
    bool Initialize(std::optional<bool> ignore);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f73d0
    static void Construct();
};

// Linux XP2 RVA 0x2436290
struct AdjustPlayerGovernorPoints {
    Simulation::Governors::Int amount;
    bool Initialize(std::optional<Simulation::Governors::Int> delta_q8);
    bool Apply(GameCore::Player::Governors&) const;
    bool Remove(GameCore::Player::Governors&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258e110
    static void Construct();
};

// Linux XP2 RVA 0x2437570
struct AdjustChangeResourcePowerProvidedGovernor {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e8a00
    static void Construct();
};

// Linux XP2 RVA 0x2435a50
struct AdjustCityCanPurchaseDistricts {
    bool enabled = false;
    bool Initialize(std::optional<bool> can_purchase);
    bool Apply(GameCore::Player::Governors&, Simulation::Governors::Site&) const;
    bool Remove(GameCore::Player::Governors&, Simulation::Governors::Site&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2578cd0
    static void Construct();
};

// Linux XP2 RVA 0x2437550
struct AdjustCanFaithPurchaseDistricts {
    bool enabled = false;
    bool Initialize(std::optional<bool> can_purchase);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e84a0
    static void Construct();
};

// Linux XP2 RVA 0x24378f0
struct AdjustExtraHealGovernor {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f2040
    static void Construct();
};

// Linux XP2 RVA 0x2437910
struct AdjustFeatureNoImprovementAppealGovernor {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f25a0
    static void Construct();
};

// Linux XP2 RVA 0x2436ca0
struct GovernorAdjustCityTokensGranted {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x259f990
    static void Construct();
};

// Linux XP2 RVA 0x2436cc0
struct GovernorAdjustCityTokensGrantedModifier {
    Simulation::Governors::Int percent = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> percent_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x259fef0
    static void Construct();
};

// Linux XP2 RVA 0x2436c80
struct GovernorAdjustCityCopyLuxuriesForImport {
    bool Initialize();
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x259f430
    static void Construct();
};

// Linux XP2 RVA 0x2438b40
struct GovernorAdjustCityCopyStrategicsForImport {
    bool Initialize();
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261e500
    static void Construct();
};

// Linux XP2 RVA 0x24379e0
struct AdjustGovernorAlliancePoints {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f42f0
    static void Construct();
};

// Spelling follows the XP2 effect class.
// Linux XP2 RVA 0x2437a00
struct AdjustGovernorGrievenceScore {
    Simulation::Governors::Int score = 0, turns = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> score_q8, std::optional<Simulation::Governors::Int> turns_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f4850
    static void Construct();
};

// Linux XP2 RVA 0x24381e0
struct AdjustPreventStructuralDamage {
    bool prevent = false;
    bool Initialize(std::optional<bool> value);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2609760
    static void Construct();
};

} // namespace GameEffects::Effects
