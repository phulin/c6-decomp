#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class ExploreEntireMap : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2369820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434300
    virtual ~ExploreEntireMap();
    // XP2 declaration 0x24e1440
    ExploreEntireMap();
};

} // namespace xp2::GameEffects::Effects
