#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlayerFaithFromHarvest : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236bb10
    static const char * GetTypeName();
    // XP2 declaration 0x236bb20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434670
    virtual ~GrantPlayerFaithFromHarvest();
    // XP2 declaration 0x24e9710
    GrantPlayerFaithFromHarvest();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
