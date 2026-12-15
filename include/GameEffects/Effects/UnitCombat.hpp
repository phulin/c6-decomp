#pragma once

#include "GameEffects/Effects/Attachment.hpp"

#include "GameCore/Unit/CombatModifiers.hpp"

namespace GameEffects::Effects {

enum class StrengthTypes : int { MELEE = 1, RANGED, BOMBARD, ANTIAIR };

// Linux XP2 RVA 0x2433350 0x24c23a0
struct AdjustUnitMovement : UnitEffect {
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

// Linux XP2 RVA 0x2432cc0 0x24b3180
struct AdjustUnitClearTerrainStartMovement : UnitEffect {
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

// Linux XP2 RVA 0x2433040 0x24ba7f0
struct AdjustUnitFriendlyTerritoryStartMovement : UnitEffect {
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

// Linux XP2 RVA 0x2438570 0x2612880
struct AdjustUnitEnemyTerritoryStartMovement : UnitEffect {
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

// Linux XP2 RVA 0x2432e60 0x24b6770
struct AdjustUnitEnterForeignLands : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_Enter;
};

// Linux XP2 RVA 0x2432ea0 0x24b7230
struct AdjustUnitEscortMobility : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bEscortMobility;
};

// Linux XP2 RVA 0x2433180 0x24bddb0
struct AdjustUnitIgnoreCliffWalls : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_Ignore;
};

// Linux XP2 RVA 0x24331c0 0x24be870
struct AdjustUnitIgnoreRivers : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Ignore;
};

// Linux XP2 RVA 0x24331e0 0x24bedd0
struct AdjustUnitIgnoreShores : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_Ignore;
};

// Linux XP2 RVA 0x2433450 0x24c3e80
struct AdjustUnitNumAttacks : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iNumAttacks;
};

// Linux XP2 RVA 0x2432bf0 0x24b16a0
struct AdjustUnitBarbarianCombat : UnitEffect {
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

// Linux XP2 RVA 0x2433020 0x24ba290
struct AdjustUnitFriendlyTerritoryCombat : UnitEffect {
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

// Linux XP2 RVA 0x2433160 0x24bd850
struct AdjustUnitHolyCitiesCombatModifier : UnitEffect {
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

// Linux XP2 RVA 0x2433310 0x24c18e0
struct AdjustUnitMilitaryPoliciesCombatModifier : UnitEffect {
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

// Linux XP2 RVA 0x24333c0 0x24c2e60
struct AdjustUnitNeighborCombatModifier : UnitEffect {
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

// Linux XP2 RVA 0x2433490 0x24c4940
struct AdjustUnitPerLuxuryAttackModifier : UnitEffect {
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

// Linux XP2 RVA 0x24334b0 0x24c4ea0
struct AdjustUnitPlunderYields : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
    GameCore::TerritoryTypes m_Territory;
};

// Linux XP2 RVA 0x2433730 0x24c9b10
struct AdjustUnitStrengthReductionForDamageModifier : UnitEffect {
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

// Linux XP2 RVA 0x2433820 0x24cbb80
struct AdjustUnitWaterProtection : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iWaterResistance;
};

// Linux XP2 RVA 0x2437360 0x25e3920
struct AdjustAdjacentLevyCombatBonus : UnitEffect {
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

// Linux XP2 RVA 0x2437be0 0x25f9970
struct AdjustNumberAlliesCombatBonus : UnitEffect {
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

// Linux XP2 RVA 0x2438460 0x26102e0
struct AdjustUnitAgainstDistrictCombatBonus : UnitEffect {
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

// Linux XP2 RVA 0x2438480 0x2610840
struct AdjustUnitAntiAirStrength : UnitEffect {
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

// Linux XP2 RVA 0x2438630 0x26148c0
struct AdjustUnitPerUnusedMovementCombatBonus : UnitEffect {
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

// Linux XP2 RVA 0x2432b70 0x24b0120
struct AdjustUnitAdvancedPillaging : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_UseAdvancedPillaging;
};

// Linux XP2 RVA 0x2432c80 0x24b26c0
struct AdjustUnitBypassWalls : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_Enable;
};

// Linux XP2 RVA 0x2432ca0 0x24b2c20
struct AdjustUnitCannotAttack : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_Disable;
};

// Linux XP2 RVA 0x2432e00 0x24b5760
struct AdjustUnitEnableWallAttack : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Enable;
};

// Linux XP2 RVA 0x2432fb0 0x24b97d0
struct AdjustUnitForceRetreat : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bForceRetreat;
};

// Linux XP2 RVA 0x2433430 0x24c3920
struct AdjustUnitNoReductionForDamage : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bNoReduction;
};

// Linux XP2 RVA 0x24385b0 0x2613340
struct AdjustUnitIgnoreRangedVsDistrictPenalty : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bIgnore;
};

// Linux XP2 RVA 0x2433800 0x24cb620
struct AdjustUnitWMDProtection : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iBlastResistance;
    int m_iFalloutResistance;
};

// Linux XP2 RVA 0x2436500 0x2594320
struct AdjustUnitDiploVizCombatModifier : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
    bool m_bDeltaWithOpponent;
};

// Linux XP2 RVA 0x2432d00 0x24b3c40
struct AdjustUnitCombatStrength : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
    StrengthTypes m_eType;
};

} // namespace GameEffects::Effects
