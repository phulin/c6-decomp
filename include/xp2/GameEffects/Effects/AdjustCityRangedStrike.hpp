#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityRangedStrike : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23478a0
    static const char * GetTypeName();
    // XP2 declaration 0x23478b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431440
    virtual ~AdjustCityRangedStrike();
    // XP2 declaration 0x24779d0
    AdjustCityRangedStrike();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
