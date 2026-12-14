#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class CityRecommissionReactor : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d98e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d98f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438850
    virtual ~CityRecommissionReactor();
    // XP2 declaration 0x2618430
    CityRecommissionReactor();
};

} // namespace xp2::GameEffects::Effects
