#pragma once

#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432040 0x24946e0
struct AdjustPlayerEnforceBorders : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bEnable;
};

// Linux XP2 RVA 0x24374f0 0x25e7480
struct AdjustBlockEntryUnitType : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::UnitTypes m_eUnitType;
};

// Linux XP2 RVA 0x2432250 0x2499860
struct AdjustPlayerOtherGovernmentIntolerance : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iOtherGovernmentIntoleranceMod1;
    int m_iOtherGovernmentIntoleranceMod2;
};

// Linux XP2 RVA 0x24363b0
struct AdjustPlayerWarmongerMultiplier : PlayerEffect {
    AdjustPlayerWarmongerMultiplier();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::FixedPoint m_amount;
};

// Linux XP2 RVA 0x2438c00 0x26206c0
struct PlayerAdjustFavorFromDelegations : PlayerEffect {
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

// Linux XP2 RVA 0x2438c20 0x2620c20
struct PlayerAdjustFavorFromEmbassies : PlayerEffect {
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

// Linux XP2 RVA 0x2431f80 0x24926a0
struct AdjustPlayerAlliedWarWarmongerDiscount : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Discount;
};

// Linux XP2 RVA 0x2432190 0x2497820
struct AdjustPlayerJointWarExperience : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Range;
};

// Linux XP2 RVA 0x24321b0 0x2497d80
struct AdjustPlayerJointWarPlunder : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Multiplier;
};

// Linux XP2 RVA 0x24321f0 0x2498840
struct AdjustPlayerMaxWarmongerPercent : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_MaxPercent;
};

// Linux XP2 RVA 0x2433880 0x24ccba0
struct AdjustWarWeariness : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bEnemy;
    bool m_bDomestic;
    bool m_bOverall;
    int m_iAmount;
};

// Linux XP2 RVA 0x2435f10 0x2584a90
struct AdjustPlayerAlliancePointsForCommonEnemyModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_AlliancePoints;
};

// Linux XP2 RVA 0x2435f30 0x2584ff0
struct AdjustPlayerAlliancePointsForModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_AlliancePoints;
};

// Linux XP2 RVA 0x2435f50 0x2585550
struct AdjustPlayerAlliancePointsForTradeModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_AlliancePoints;
};

// Linux XP2 RVA 0x2437a80 0x25f5dd0
struct AdjustGrievanceDecay : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2437aa0 0x25f6330
struct AdjustGrievanceGeneration : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2438ae0 0x261d500
struct DisableGrievanceDecay : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    bool m_Disable;
};

// Linux XP2 RVA 0x2436700 0x2436730 0x2597e90
struct AlliancePlayerCultureSharingWithAlly : AllianceEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using AllianceEffect::Apply;
    using AllianceEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference, PlayerReference) override;
    bool Remove(PlayerReference, PlayerReference) override;

private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

// Linux XP2 RVA 0x2436750 0x2436780 0x25983f0
struct AlliancePlayerEnvoyPointsPerAllyTributary : AllianceEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using AllianceEffect::Apply;
    using AllianceEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference, PlayerReference) override;
    bool Remove(PlayerReference, PlayerReference) override;

private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

// Linux XP2 RVA 0x24367a0 0x24367d0 0x2598950
struct AlliancePlayerReligiousPressure : AllianceEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using AllianceEffect::Apply;
    using AllianceEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference, PlayerReference) override;
    bool Remove(PlayerReference, PlayerReference) override;

private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

// Linux XP2 RVA 0x24367f0 0x2436820 0x2598eb0
struct AlliancePlayerResearchAgreement : AllianceEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using AllianceEffect::Apply;
    using AllianceEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference, PlayerReference) override;
    bool Remove(PlayerReference, PlayerReference) override;

private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

// Linux XP2 RVA 0x2436840 0x2436870 0x2599410
struct AlliancePlayerScienceForAllyTechs : AllianceEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using AllianceEffect::Apply;
    using AllianceEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference, PlayerReference) override;
    bool Remove(PlayerReference, PlayerReference) override;

private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

// Linux XP2 RVA 0x2436890 0x24368c0 0x2599970
struct AlliancePlayerTourismSharingWithAlly : AllianceEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using AllianceEffect::Apply;
    using AllianceEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference, PlayerReference) override;
    bool Remove(PlayerReference, PlayerReference) override;

private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

// Linux XP2 RVA 0x24368e0 0x2436910 0x2599ed0
struct AlliancePlayerFaithIncomeFromAllyReligion : AllianceEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using AllianceEffect::Apply;
    using AllianceEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference, PlayerReference) override;
    bool Remove(PlayerReference, PlayerReference) override;

private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

} // namespace GameEffects::Effects
