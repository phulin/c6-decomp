#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitNWDeferredCharges : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359a70
    static const char * GetTypeName();
    // XP2 declaration 0x2359a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433370
    // XP2 declaration 0x24333a0
    virtual ~AdjustUnitNWDeferredCharges();
    // XP2 declaration 0x24c2900
    AdjustUnitNWDeferredCharges();
private:
    int m_Amount;  // 0x8
    xp2::Type<"const GameEffects::ModifierObjectReference"> m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
