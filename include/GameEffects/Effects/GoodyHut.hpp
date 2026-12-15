#pragma once

#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434a30
struct GrantYield : PlayerEffect {
    GrantYield();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

    GameCore::YieldTypes m_Yield;
    int m_Amount;
    bool m_ScaleWithGameSpeed;
};

// Linux XP2 RVA 0x2434a50
struct GrantYieldBasedOnCurrentYieldRate : PlayerEffect {
    GrantYieldBasedOnCurrentYieldRate();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

    GameCore::YieldTypes m_YieldToGrant;
    GameCore::YieldTypes m_YieldToBaseOn;
    ArgumentNumeric m_Multiplier;
};

// Linux XP2 RVA 0x2433060
struct AdjustUnitGrantExperience : UnitEffect {
    AdjustUnitGrantExperience();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    bool SupportsRemove() const override;

    int m_Amount;
};

// Linux XP2 RVA 0x2434860
struct GrantRelic : PlayerEffect {
    GrantRelic();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

    int m_Amount;
    GameCore::RelicSource m_eRelicSource;
};

// Linux XP2 RVA 0x2432310
struct AdjustPlayerRandomTechnologyBoostGoodyHut : PlayerEffect {
    AdjustPlayerRandomTechnologyBoostGoodyHut();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

    int m_Amount;
    GameCore::BoostSource m_eSource;
};

// Linux XP2 RVA 0x24322f0
struct AdjustPlayerRandomCivicBoostGoodyHut : PlayerEffect {
    AdjustPlayerRandomCivicBoostGoodyHut();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

    int m_Amount;
    GameCore::BoostSource m_eSource;
};

// Linux XP2 RVA 0x2434650
struct GrantInfluenceToken : PlayerEffect {
    GrantInfluenceToken();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2437b80
struct AdjustMostAdvancedStrategicResourceCount : PlayerEffect {
    AdjustMostAdvancedStrategicResourceCount();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

    int m_Amount;
};

// Linux XP2 RVA 0x24337e0
struct AdjustUnitUpgradeGoodyHut : UnitEffect {
    AdjustUnitUpgradeGoodyHut();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    bool SupportsRemove() const override;

    int m_Amount;
};

// Linux XP2 RVA 0x24313a0
struct AdjustCityPopulation : CityEffect {
    AdjustCityPopulation();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

    int m_Amount;
};

// Linux XP2 RVA 0x24345c0
struct GrantFreeUnitInCity : CityEffect {
    GrantFreeUnitInCity();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    bool SupportsRemove() const override;

    GameCore::UnitTypes m_UnitType;
    int m_Amount;
    bool m_AllowUniqueOverride;
};

// Linux XP2 RVA 0x2434550
struct GrantFreeUnitByClass : CityEffect {
    GrantFreeUnitByClass();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    bool SupportsRemove() const override;

    GameCore::UnitPromotionClassTypes m_eClass;
};

} // namespace GameEffects::Effects
