#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityNationalParkTourism : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf000
    static const char * GetTypeName();
    // XP2 declaration 0x23cf010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24376b0
    virtual ~AdjustCityNationalParkTourism();
    // XP2 declaration 0x25ebfc0
    AdjustCityNationalParkTourism();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
