#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236ebd0
    static const char * GetTypeName();
    // XP2 declaration 0x236ebe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434a30
    virtual ~GrantYield();
    // XP2 declaration 0x24f2550
    GrantYield();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
    bool m_ScaleWithGameSpeed;  // 0x10
};

} // namespace xp2::GameEffects::Effects
