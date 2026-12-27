#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitNWDeferredCharges final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
    const GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x2359a70
    static const char * GetTypeName();
    // XP2 declaration 0x2359a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359a90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2359b10
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2359b30
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
