#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAllianceFavorMultiplier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d25a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d25b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437c20
    virtual ~AdjustPlayerAllianceFavorMultiplier();
    // XP2 declaration 0x25fa430
    AdjustPlayerAllianceFavorMultiplier();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
