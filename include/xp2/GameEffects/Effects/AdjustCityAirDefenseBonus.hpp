#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAirDefenseBonus : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a24c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a24d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435970
    virtual ~AdjustCityAirDefenseBonus();
    // XP2 declaration 0x2576730
    AdjustCityAirDefenseBonus();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
