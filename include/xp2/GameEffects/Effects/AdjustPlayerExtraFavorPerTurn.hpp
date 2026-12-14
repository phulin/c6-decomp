#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerExtraFavorPerTurn : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3710
    static const char * GetTypeName();
    // XP2 declaration 0x23d3720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437e00
    virtual ~AdjustPlayerExtraFavorPerTurn();
    // XP2 declaration 0x25ff010
    AdjustPlayerExtraFavorPerTurn();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
