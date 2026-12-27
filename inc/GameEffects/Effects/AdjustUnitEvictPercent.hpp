#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitEvictPercent final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
    const GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x23572f0
    static const char * GetTypeName();
    // XP2 declaration 0x2357300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357310
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357390
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23573b0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
