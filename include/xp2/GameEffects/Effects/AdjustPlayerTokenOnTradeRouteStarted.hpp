#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTokenOnTradeRouteStarted : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2350bd0
    static const char * GetTypeName();
    // XP2 declaration 0x2350be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432430
    virtual ~AdjustPlayerTokenOnTradeRouteStarted();
    // XP2 declaration 0x249e020
    AdjustPlayerTokenOnTradeRouteStarted();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
