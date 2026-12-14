#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantCityRoadToCapital : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2369cb0
    static const char * GetTypeName();
    // XP2 declaration 0x2369cc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24343b0
    virtual ~GrantCityRoadToCapital();
    // XP2 declaration 0x24e2f00
    GrantCityRoadToCapital();
};

} // namespace xp2::GameEffects::Effects
