#pragma once

#include "GameEffects/Effects/UnitEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436580
struct AdjustUnitParadropAbility : UnitEffect {
    // Linux XP2 RVA 0x25958a0
    AdjustUnitParadropAbility() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_CanParadrop;
};

// Linux XP2 RVA 0x2438610
struct AdjustUnitJumpAbility : UnitEffect {
    // Linux XP2 RVA 0x2614360
    AdjustUnitJumpAbility() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iJumpRange;
};

// Linux XP2 RVA 0x2433600
struct AdjustUnitRaiding : UnitEffect {
    // Linux XP2 RVA 0x24c7010
    AdjustUnitRaiding() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bCanRaid;
    int m_iRaidBonus;
};

// Linux XP2 RVA 0x2438440
struct AdjustUnitAdvancedCoastalRaid : UnitEffect {
    // Linux XP2 RVA 0x260fd80
    AdjustUnitAdvancedCoastalRaid() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_UseAdvancedCoastalRaid;
};

// Linux XP2 RVA 0x2433be0
struct CityLevyUnitsInTerritory : CityEffect {
    // Linux XP2 RVA 0x24d2a70
    CityLevyUnitsInTerritory() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::UnitTypes m_eUnitType;
    int m_iTurnDuration;
};

// Linux XP2 RVA 0x2430e90
struct AddExpendedGreatPersonTiles : CityEffect {
    // Linux XP2 RVA 0x2469ab0
    AddExpendedGreatPersonTiles() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::BuildingTypes m_eBuilding;
    GameCore::GreatWorkSlotTypes m_eSlotType;
    int m_iAmount;
};

} // namespace GameEffects::Effects
