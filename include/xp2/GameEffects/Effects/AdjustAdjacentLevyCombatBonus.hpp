#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAdjacentLevyCombatBonus : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23cd050
    static const char * GetTypeName();
    // XP2 declaration 0x23cd060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437360
    virtual ~AdjustAdjacentLevyCombatBonus();
    // XP2 declaration 0x25e3920
    AdjustAdjacentLevyCombatBonus();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
