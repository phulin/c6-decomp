#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityReligiousCombatBonus : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a37e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a37f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435bf0
    virtual ~AdjustCityReligiousCombatBonus();
    // XP2 declaration 0x257d2f0
    AdjustCityReligiousCombatBonus();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
