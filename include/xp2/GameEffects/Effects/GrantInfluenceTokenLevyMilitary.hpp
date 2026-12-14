#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantInfluenceTokenLevyMilitary : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23dcdf0
    static const char * GetTypeName();
    // XP2 declaration 0x23dce00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438b80
    virtual ~GrantInfluenceTokenLevyMilitary();
    // XP2 declaration 0x261efc0
    GrantInfluenceTokenLevyMilitary();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
