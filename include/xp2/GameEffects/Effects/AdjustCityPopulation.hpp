#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityPopulation : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2347330
    static const char * GetTypeName();
    // XP2 declaration 0x2347340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24313a0
    virtual ~AdjustCityPopulation();
    // XP2 declaration 0x2475d80
    AdjustCityPopulation();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
