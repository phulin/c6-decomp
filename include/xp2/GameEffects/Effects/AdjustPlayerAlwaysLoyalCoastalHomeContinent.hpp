#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAlwaysLoyalCoastalHomeContinent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d26b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d26c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437c40
    virtual ~AdjustPlayerAlwaysLoyalCoastalHomeContinent();
    // XP2 declaration 0x25fa970
    AdjustPlayerAlwaysLoyalCoastalHomeContinent();
};

} // namespace xp2::GameEffects::Effects
