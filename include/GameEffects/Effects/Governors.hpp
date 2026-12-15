#pragma once

#include "GameEffects/Effects/Attachment.hpp"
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

// Linux XP2 RVA 0x2435e90 0x25834d0
struct AdjustGovernorIdentityPressure : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int m_Amount;
    bool m_DomesticCities;
    bool m_ForeignCities;
    bool m_OncePerCity;
};

// Linux XP2 RVA 0x2436ce0 0x25a0450
struct GovernorAdjustIdentityPerTitle : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int iIdentity;
};

// Linux XP2 RVA 0x2437b00 0x25f73d0
struct AdjustIgnoreIdentityPressure : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    bool m_bIgnoreIdentityPressure;
};

// Linux XP2 RVA 0x2436290 0x258e110
struct AdjustPlayerGovernorPoints : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iGovernorPointDelta;
};

// Linux XP2 RVA 0x2437570 0x25e8a00
struct AdjustChangeResourcePowerProvidedGovernor : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2435a50 0x2578cd0
struct AdjustCityCanPurchaseDistricts : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    bool b_CanPurchase;
};

// Linux XP2 RVA 0x2437550 0x25e84a0
struct AdjustCanFaithPurchaseDistricts : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    bool m_bFaithPurchaseDistricts;
};

// Linux XP2 RVA 0x24378f0 0x25f2040
struct AdjustExtraHealGovernor : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2437910 0x25f25a0
struct AdjustFeatureNoImprovementAppealGovernor : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2436ca0 0x259f990
struct GovernorAdjustCityTokensGranted : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int iNumTokens;
};

// Linux XP2 RVA 0x2436cc0 0x259fef0
struct GovernorAdjustCityTokensGrantedModifier : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int iPercentageModifier;
};

// Linux XP2 RVA 0x2436c80 0x259f430
struct GovernorAdjustCityCopyLuxuriesForImport : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int iNumTokens;
};

// Linux XP2 RVA 0x2438b40 0x261e500
struct GovernorAdjustCityCopyStrategicsForImport : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int iNumTokens;
};

// Linux XP2 RVA 0x24379e0 0x25f42f0
struct AdjustGovernorAlliancePoints : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int m_Amount;
};

// Spelling follows the XP2 effect class.
// Linux XP2 RVA 0x2437a00 0x25f4850
struct AdjustGovernorGrievenceScore : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    int m_Score;
    int m_Turns;
};

// Linux XP2 RVA 0x24381e0 0x2609760
struct AdjustPreventStructuralDamage : GovernorEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GovernorEffect::Apply;
    using GovernorEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GovernorReference) override;
    bool Remove(GovernorReference) override;

private:
    bool m_bPreventStructuralDamage;
};

} // namespace GameEffects::Effects
