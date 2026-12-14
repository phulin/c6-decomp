#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityEntertainment : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ce600
    static const char * GetTypeName();
    // XP2 declaration 0x23ce610
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437590
    virtual ~AdjustCityEntertainment();
    // XP2 declaration 0x25e8f60
    AdjustCityEntertainment();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
