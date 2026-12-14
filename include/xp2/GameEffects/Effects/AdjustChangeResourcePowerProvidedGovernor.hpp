#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustChangeResourcePowerProvidedGovernor : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23ce520
    static const char * GetTypeName();
    // XP2 declaration 0x23ce530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437570
    virtual ~AdjustChangeResourcePowerProvidedGovernor();
    // XP2 declaration 0x25e8a00
    AdjustChangeResourcePowerProvidedGovernor();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
