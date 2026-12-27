#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustAdjacentLevyCombatBonus final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23cd050
    static const char * GetTypeName();
    // XP2 declaration 0x23cd060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cd070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cd0f0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23cd110
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
