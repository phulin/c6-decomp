#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustNumberAlliesCombatBonus : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d2360
    static const char * GetTypeName();
    // XP2 declaration 0x23d2370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437be0
    virtual ~AdjustNumberAlliesCombatBonus();
    // XP2 declaration 0x25f9970
    AdjustNumberAlliesCombatBonus();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
