#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteDestinationYieldForAllyRoute : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2350df0
    static const char * GetTypeName();
    // XP2 declaration 0x2350e00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432470
    virtual ~AdjustPlayerTradeRouteDestinationYieldForAllyRoute();
    // XP2 declaration 0x249eb10
    AdjustPlayerTradeRouteDestinationYieldForAllyRoute();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
