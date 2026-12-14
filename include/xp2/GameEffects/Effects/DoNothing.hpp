#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class DoNothing : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2327d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430a40
    virtual ~DoNothing();
    // XP2 declaration 0x243fdf0
    DoNothing();
};

} // namespace xp2::GameEffects::Effects
