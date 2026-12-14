#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldPerTerrainClassCitiesImprovement : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf930
    static const char * GetTypeName();
    // XP2 declaration 0x23cf940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24377f0
    virtual ~AdjustCityYieldPerTerrainClassCitiesImprovement();
    // XP2 declaration 0x25ef540
    AdjustCityYieldPerTerrainClassCitiesImprovement();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    GameCore::ImprovementTypes m_Improvement;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
