#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityProductionBuilding : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2347410
    static const char * GetTypeName();
    // XP2 declaration 0x23474a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24313c0
    virtual ~AdjustCityProductionBuilding();
    // XP2 declaration 0x24762e0
    AdjustCityProductionBuilding();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
