#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerRandomTechnologyBoostGoodyHut : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234fdf0
    static const char * GetTypeName();
    // XP2 declaration 0x234fe00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432310
    virtual ~AdjustPlayerRandomTechnologyBoostGoodyHut();
    // XP2 declaration 0x249ba10
    AdjustPlayerRandomTechnologyBoostGoodyHut();
private:
    int m_Amount;  // 0x8
    GameCore::BoostSource m_eSource;  // 0xc
};

} // namespace xp2::GameEffects::Effects
