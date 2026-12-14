#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitAgainstDistrictCombatBonus : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d76d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d76e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438460
    virtual ~AdjustUnitAgainstDistrictCombatBonus();
    // XP2 declaration 0x26102e0
    AdjustUnitAgainstDistrictCombatBonus();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
