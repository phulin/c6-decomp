#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AllDistrictsCultureBomb : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d8ac0
    static const char * GetTypeName();
    // XP2 declaration 0x23d8ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438720
    virtual ~AllDistrictsCultureBomb();
    // XP2 declaration 0x2616910
    AllDistrictsCultureBomb();
};

} // namespace xp2::GameEffects::Effects
