#pragma once
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "FixedPointT.hpp"
#include "XP2/Types.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432740
struct AdjustPlayerYieldModifierPerEarnedGreatPerson : PlayerEffect {
    AdjustPlayerYieldModifierPerEarnedGreatPerson();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2431e00
struct AdjustGreatPersonPatronageDiscountPercent : PlayerEffect {
    AdjustGreatPersonPatronageDiscountPercent();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x2431e20
struct AdjustGreatPersonPointPercent : PlayerEffect {
    AdjustGreatPersonPointPercent();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    int m_Amount;
};

// Linux XP2 RVA 0x2431e40
struct AdjustGreatPersonPoints : PlayerEffect {
    AdjustGreatPersonPoints();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2431e60
struct AdjustGreatPersonPointsRefundPercent : PlayerEffect {
    AdjustGreatPersonPointsRefundPercent();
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

// Linux XP2 RVA 0x2432080 0x24951a0
struct AdjustPlayerFreeGreatPersonPoints : PlayerEffect {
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

// Linux XP2 RVA 0x2437bc0
struct AdjustNoGreatPersonPoints : PlayerEffect {
    AdjustNoGreatPersonPoints();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
};

// Linux XP2 RVA 0x2431de0
struct AdjustGreatPersonGuarantee : PlayerEffect {
    AdjustGreatPersonGuarantee();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    GameCore::EraTypes m_Era;
};

// Linux XP2 RVA 0x24344d0
struct GrantFreeGreatPersonClassInCity : CityEffect {
    GrantFreeGreatPersonClassInCity();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
    int m_Amount;
};

// Linux XP2 RVA 0x2435ab0
struct AdjustCityGreatPersonPointsModifier : CityEffect {
    AdjustCityGreatPersonPointsModifier();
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

// Linux XP2 RVA 0x24312e0
struct AdjustCityHappinessGreatPerson : CityEffect {
    AdjustCityHappinessGreatPerson();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::HappinessTypes m_eHappiness;
    GameCore::GreatPersonClassTypes m_eGreatPersonClassType;
    int m_iAmount;
};

// Linux XP2 RVA 0x2435de0
struct AdjustDistrictGreatPersonPoints : DistrictEffect {
    AdjustDistrictGreatPersonPoints();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    GameCore::FixedPoint m_Amount;
    bool m_Type;
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
};

// Linux XP2 RVA 0x24330c0 0x24bbd70
struct AdjustUnitGreatPersonCharges : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2433080
struct AdjustUnitGreatPeoplePointsPerKill : UnitEffect {
    AdjustUnitGreatPeoplePointsPerKill();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
    int m_Amount;
};

// Linux XP2 RVA 0x24330a0
struct AdjustUnitGreatPeoplePointsPerKillStrength : UnitEffect {
    AdjustUnitGreatPeoplePointsPerKillStrength();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
    int m_Amount;
};

} // namespace GameEffects::Effects
