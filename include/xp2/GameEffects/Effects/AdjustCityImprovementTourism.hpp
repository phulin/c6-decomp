#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityImprovementTourism : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cef20
    static const char * GetTypeName();
    // XP2 declaration 0x23cef30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437690
    virtual ~AdjustCityImprovementTourism();
    // XP2 declaration 0x25eba60
    AdjustCityImprovementTourism();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
