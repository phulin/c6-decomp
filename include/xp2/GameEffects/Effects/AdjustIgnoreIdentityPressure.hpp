#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustIgnoreIdentityPressure : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23d1af0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437b00
    virtual ~AdjustIgnoreIdentityPressure();
    // XP2 declaration 0x25f73d0
    AdjustIgnoreIdentityPressure();
private:
    bool m_bIgnoreIdentityPressure;  // 0x8
};

} // namespace xp2::GameEffects::Effects
