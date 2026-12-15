#pragma once

#include "GameEffects/Effects/CityEffect.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "XP2/Types.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435fb0 0x2586570
struct AdjustPlayerCulturalIdentityPressureRadiusFromCapital : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24362b0 0x258e6a0
struct AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x24362f0 0x258f170
struct AdjustPlayerLoyaltyMartialLawModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iDelta;
};

// Linux XP2 RVA 0x2436310 0x258f6d0
struct AdjustPlayerPostCombatLoyalty : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iDelta;
    bool m_bAffectLocal;
    int m_iAdditionalGoldenAge;
};

// Linux XP2 RVA 0x2436330 0x258fc30
struct AdjustPlayerPostPillageLoyalty : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iDelta;
    bool m_bAffectLocal;
};

// Linux XP2 RVA 0x2438040 0x26051a0
struct AdjustPlayerSkipFreeCityStepModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_Skip;
};

// Linux XP2 RVA 0x2437c40 0x25fa970
struct AdjustPlayerAlwaysLoyalCoastalHomeContinent : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
};

// Linux XP2 RVA 0x2437ac0 0x25f68c0
struct AdjustIdentityPerTurnFromNearbyGreatWorks : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_DomesticCities;
    bool m_ForeignCities;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2437ae0 0x25f6e60
struct AdjustIdentityPerTurnFromNearbyWonders : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_DomesticCities;
    bool m_ForeignCities;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x24359f0 0x2577cb0
struct AdjustCityAlwaysLoyal : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    bool b_AlwaysLoyal;
};

// Linux XP2 RVA 0x2435af0 0x257a7e0
struct AdjustCityIdentityPerCitizen : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2435b10 0x257ad50
struct AdjustCityIdentityPerTurn : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2435b30 0x257b2b0
struct AdjustCityIdentityPressure : CityEffect {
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

// Linux XP2 RVA 0x2435b50 0x257b810
struct AdjustCityIdentityPressureFromAges : CityEffect {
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

// Linux XP2 RVA 0x2437b40 0x25f7e90
struct AdjustLoyaltyFromGreatWorksCitizenModifier : CityEffect {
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

// Linux XP2 RVA 0x2436d30 0x25a0f40
struct GrantCityLoyalty : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameEffects::ArgumentNumeric m_Amount;
};

} // namespace GameEffects::Effects
