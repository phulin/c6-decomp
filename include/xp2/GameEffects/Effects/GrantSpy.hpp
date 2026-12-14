#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantSpy : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236d170
    static const char * GetTypeName();
    // XP2 declaration 0x236d180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434880
    virtual ~GrantSpy();
    // XP2 declaration 0x24eef40
    GrantSpy();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
