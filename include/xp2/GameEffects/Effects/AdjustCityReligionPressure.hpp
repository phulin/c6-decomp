#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityReligionPressure : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3700
    static const char * GetTypeName();
    // XP2 declaration 0x23a3710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435bd0
    virtual ~AdjustCityReligionPressure();
    // XP2 declaration 0x257cd90
    AdjustCityReligionPressure();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
