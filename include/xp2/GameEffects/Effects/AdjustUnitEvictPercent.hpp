#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEvictPercent : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23572f0
    static const char * GetTypeName();
    // XP2 declaration 0x2357300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ec0
    // XP2 declaration 0x2432ef0
    virtual ~AdjustUnitEvictPercent();
    // XP2 declaration 0x24b7790
    AdjustUnitEvictPercent();
private:
    int m_Amount;  // 0x8
    xp2::Type<"const GameEffects::ModifierObjectReference"> m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
