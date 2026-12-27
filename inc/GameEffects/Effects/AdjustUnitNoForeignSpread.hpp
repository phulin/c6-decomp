#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitNoForeignSpread final : public GameEffects::Effects::UnitEffect {
    bool m_NoSpread;
    const GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x2359c30
    static const char * GetTypeName();
    // XP2 declaration 0x2359c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359c50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2359cb0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2359cd0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
