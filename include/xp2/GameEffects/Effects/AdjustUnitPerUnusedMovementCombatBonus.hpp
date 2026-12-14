#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPerUnusedMovementCombatBonus : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d8300
    static const char * GetTypeName();
    // XP2 declaration 0x23d8310
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438630
    virtual ~AdjustUnitPerUnusedMovementCombatBonus();
    // XP2 declaration 0x26148c0
    AdjustUnitPerUnusedMovementCombatBonus();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
