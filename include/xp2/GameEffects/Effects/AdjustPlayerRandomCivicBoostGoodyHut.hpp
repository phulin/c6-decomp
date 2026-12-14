#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerRandomCivicBoostGoodyHut : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234fc70
    static const char * GetTypeName();
    // XP2 declaration 0x234fc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24322f0
    virtual ~AdjustPlayerRandomCivicBoostGoodyHut();
    // XP2 declaration 0x249b4b0
    AdjustPlayerRandomCivicBoostGoodyHut();
private:
    int m_Amount;  // 0x8
    GameCore::BoostSource m_eSource;  // 0xc
};

} // namespace xp2::GameEffects::Effects
