#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class NoCultureBorderExpansion : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23dd460
    static const char * GetTypeName();
    // XP2 declaration 0x23dd470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438be0
    virtual ~NoCultureBorderExpansion();
    // XP2 declaration 0x2620160
    NoCultureBorderExpansion();
};

} // namespace xp2::GameEffects::Effects
