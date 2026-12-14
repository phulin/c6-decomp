#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"
#include "xp2/GameEffects/Effects/TooltippedTrackedValue.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerDiplomaticVP : public GameEffects::Effects::PlayerEffect, private GameEffects::Effects::TooltippedTrackedValue {
public:
    // XP2 declaration 0x23d32d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d32e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437d80
    // XP2 declaration 0x2437da0
    virtual ~AdjustPlayerDiplomaticVP();
    // XP2 declaration 0x25fdf90
    AdjustPlayerDiplomaticVP();
private:
    bool m_bVictoryResolution;  // 0x30
};

} // namespace xp2::GameEffects::Effects
