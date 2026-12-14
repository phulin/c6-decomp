#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitConvertsBarbarians : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23568b0
    static const char * GetTypeName();
    // XP2 declaration 0x23568c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432d40
    // XP2 declaration 0x2432d70
    virtual ~AdjustUnitConvertsBarbarians();
    // XP2 declaration 0x24b4710
    AdjustUnitConvertsBarbarians();
private:
    int m_Converts;  // 0x8
    xp2::Type<"const GameEffects::ModifierObjectReference"> m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
