#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitSpreadCharges : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235b560
    static const char * GetTypeName();
    // XP2 declaration 0x235b570
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24336e0
    // XP2 declaration 0x2433710
    virtual ~AdjustUnitSpreadCharges();
    // XP2 declaration 0x24c95b0
    AdjustUnitSpreadCharges();
private:
    int m_Amount;  // 0x8
    GameEffects::ModifierObjectReference m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
