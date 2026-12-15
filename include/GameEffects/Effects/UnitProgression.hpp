#pragma once
#include "Types/Vector.hpp"
#include "GameEffects/Effects/Attachment.hpp"

#include "GameCore/Unit/Progression.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace Simulation::UnitOperations { struct Disabled; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24317d0
struct AdjustCorpsArmyPrereq : PlayerEffect {
    // Linux XP2 RVA 0x247fda0
    AdjustCorpsArmyPrereq() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    bool m_bCorps;
    GameCore::DomainTypes m_eDomain;
    GameCore::CivicTypes m_eCivic;
    GameCore::TechTypes m_eTech;
};

// Linux XP2 RVA 0x2435cf0
struct AdjustCorpsArmyModifiedStrength : PlayerEffect {
    // Linux XP2 RVA 0x257fe30
    AdjustCorpsArmyModifiedStrength() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bCorps;
    GameCore::DomainTypes m_eDomain;
    int m_iAmount;
};

// Linux XP2 RVA 0x2432bb0 0x24b0be0
struct AdjustUnitAttackExperienceModifier : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2432c10 0x2432c40
struct AdjustUnitBuildCharges : UnitEffect {
    // Linux XP2 RVA 0x24b1c00
    AdjustUnitBuildCharges() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
    GameCore::UnitTypes m_UnitTypeIndex;
    GameEffects::ModifierObjectReference m_Owner;
};

// Linux XP2 RVA 0x2432f30 0x24b8250
struct AdjustUnitExperienceLevel : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2432f50 0x24b87b0
struct AdjustUnitExperienceModifier : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x24332f0 0x24c1380
struct AdjustUnitMilitaryFormation : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::MilitaryFormationTypes m_eFormationType;
};

// Linux XP2 RVA 0x2433370 0x24333a0
struct AdjustUnitNWDeferredCharges : UnitEffect {
    // Linux XP2 RVA 0x24c2900
    AdjustUnitNWDeferredCharges() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
    const GameEffects::ModifierObjectReference m_Owner;
};

// Linux XP2 RVA 0x2433470 0x24c43e0
struct AdjustUnitOwner : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::PlayerTypes m_OwnerID;
};

// Linux XP2 RVA 0x2433620 0x24c7570
struct AdjustUnitRelicUponDeath : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::RelicSource m_eRelicSource;
};

// Linux XP2 RVA 0x2434330 0x24e19a0
struct GrantAbility : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::UnitAbilityTypes m_Ability;
};

// Linux XP2 RVA 0x2434790 0x24347c0
struct GrantPromotion : UnitEffect {
    // Linux XP2 RVA 0x24ecd10
    GrantPromotion() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    bool SupportsRemove() const override;

private:
    Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0>> m_Promotions;
};

// Linux XP2 RVA 0x2434a10 0x24f1ff0
struct GrantUnitWithExperience : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::UnitTypes m_UnitType;
    int m_Experience;
    bool m_UniqueOverride;
};

// Linux XP2 RVA 0x2438830 0x2617ef0
struct ChangeUnitOperationAvailable : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::UnitOperationTypes m_eOperationType;
    bool m_bAvailable;
};

// Linux XP2 RVA 0x2433570 0x24c5f50
struct AdjustUnitPromoteNoFinishMoves : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    bool m_NoFinishMoves;
};

// Linux XP2 RVA 0x2438180 0x2608740
struct AdjustPlayerUnitUpgradeResourceCostDiscount : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iCostDiscount;
};

} // namespace GameEffects::Effects
