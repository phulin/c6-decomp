#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerScienceVPPerTurn : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d4c60
    static const char * GetTypeName();
    // XP2 declaration 0x23d4c70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437fe0
    virtual ~AdjustPlayerScienceVPPerTurn();
    // XP2 declaration 0x2604150
    AdjustPlayerScienceVPPerTurn();
private:
    GameCore::FixedPoint m_xAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
