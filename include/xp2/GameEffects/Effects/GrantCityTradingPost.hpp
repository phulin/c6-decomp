#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantCityTradingPost : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2369d60
    static const char * GetTypeName();
    // XP2 declaration 0x2369d70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24343d0
    virtual ~GrantCityTradingPost();
    // XP2 declaration 0x24e3440
    GrantCityTradingPost();
};

} // namespace xp2::GameEffects::Effects
