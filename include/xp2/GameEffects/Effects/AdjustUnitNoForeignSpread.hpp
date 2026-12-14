#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitNoForeignSpread : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359c30
    static const char * GetTypeName();
    // XP2 declaration 0x2359c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24333e0
    // XP2 declaration 0x2433410
    virtual ~AdjustUnitNoForeignSpread();
    // XP2 declaration 0x24c33c0
    AdjustUnitNoForeignSpread();
private:
    bool m_NoSpread;  // 0x8
    xp2::Type<"const GameEffects::ModifierObjectReference"> m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
