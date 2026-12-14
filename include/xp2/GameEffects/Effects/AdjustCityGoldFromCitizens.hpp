#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityGoldFromCitizens : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2d50
    static const char * GetTypeName();
    // XP2 declaration 0x23a2d60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435a90
    virtual ~AdjustCityGoldFromCitizens();
    // XP2 declaration 0x2579790
    AdjustCityGoldFromCitizens();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
