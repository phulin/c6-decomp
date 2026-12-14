#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGreatPersonPointPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234d1c0
    static const char * GetTypeName();
    // XP2 declaration 0x234d1d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431e20
    virtual ~AdjustGreatPersonPointPercent();
    // XP2 declaration 0x248eb00
    AdjustGreatPersonPointPercent();
private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
