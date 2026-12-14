#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityGreenEnergyTourism : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cee50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437670
    virtual ~AdjustCityGreenEnergyTourism();
    // XP2 declaration 0x25eb500
    AdjustCityGreenEnergyTourism();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
