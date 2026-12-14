#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class GovernorAdjustIdentityPerTitle : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23ade20
    static const char * GetTypeName();
    // XP2 declaration 0x23ade30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436ce0
    virtual ~GovernorAdjustIdentityPerTitle();
    // XP2 declaration 0x25a0450
    GovernorAdjustIdentityPerTitle();
private:
    int iIdentity;  // 0x8
};

} // namespace xp2::GameEffects::Effects
