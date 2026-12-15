#pragma once

#include "GameEffects/Effects/UnitEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432c60 0x24b2160
struct AdjustUnitBypassCombatUnit : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Bypass;
};

// Linux XP2 RVA 0x2438590 0x2612de0
struct AdjustUnitFightWhileEmbarked : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_bCanFight;
};

} // namespace GameEffects::Effects
