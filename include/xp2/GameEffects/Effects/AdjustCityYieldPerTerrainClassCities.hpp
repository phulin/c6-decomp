#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldPerTerrainClassCities : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf810
    static const char * GetTypeName();
    // XP2 declaration 0x23cf820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24377d0
    virtual ~AdjustCityYieldPerTerrainClassCities();
    // XP2 declaration 0x25eefe0
    AdjustCityYieldPerTerrainClassCities();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
