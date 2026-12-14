#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityCombatBonus : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2c70
    static const char * GetTypeName();
    // XP2 declaration 0x23a2c80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435a70
    virtual ~AdjustCityCombatBonus();
    // XP2 declaration 0x2579230
    AdjustCityCombatBonus();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
