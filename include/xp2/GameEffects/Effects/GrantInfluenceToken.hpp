#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantInfluenceToken : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236ba10
    static const char * GetTypeName();
    // XP2 declaration 0x236ba20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434650
    virtual ~GrantInfluenceToken();
    // XP2 declaration 0x24e91b0
    GrantInfluenceToken();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
