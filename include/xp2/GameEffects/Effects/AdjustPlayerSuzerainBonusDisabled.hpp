#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerSuzerainBonusDisabled : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d5110
    static const char * GetTypeName();
    // XP2 declaration 0x23d5120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438060
    virtual ~AdjustPlayerSuzerainBonusDisabled();
    // XP2 declaration 0x26056e0
    AdjustPlayerSuzerainBonusDisabled();
};

} // namespace xp2::GameEffects::Effects
