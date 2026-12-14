#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitForeignSpread : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357910
    static const char * GetTypeName();
    // XP2 declaration 0x2357920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432fd0
    // XP2 declaration 0x2433000
    virtual ~AdjustUnitForeignSpread();
    // XP2 declaration 0x24b9d30
    AdjustUnitForeignSpread();
private:
    int m_Amount;  // 0x8
    xp2::Type<"const GameEffects::ModifierObjectReference"> m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
