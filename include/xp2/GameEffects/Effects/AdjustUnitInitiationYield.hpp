#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitInitiationYield : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359310
    static const char * GetTypeName();
    // XP2 declaration 0x2359320
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433240
    // XP2 declaration 0x2433270
    virtual ~AdjustUnitInitiationYield();
    // XP2 declaration 0x24bfe00
    AdjustUnitInitiationYield();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
    xp2::Type<"const GameEffects::ModifierObjectReference"> m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
