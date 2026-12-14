#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerSuzerainFavorMultiplier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d52e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d52f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24380a0
    virtual ~AdjustPlayerSuzerainFavorMultiplier();
    // XP2 declaration 0x26061a0
    AdjustPlayerSuzerainFavorMultiplier();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
