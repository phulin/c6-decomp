#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldPerPopulation : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a4030
    static const char * GetTypeName();
    // XP2 declaration 0x23a4040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435cd0
    virtual ~AdjustCityYieldPerPopulation();
    // XP2 declaration 0x257f8d0
    AdjustCityYieldPerPopulation();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    float m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
