#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantAirSlots : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23699e0
    static const char * GetTypeName();
    // XP2 declaration 0x23699f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434350
    virtual ~GrantAirSlots();
    // XP2 declaration 0x24e1f00
    GrantAirSlots();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
