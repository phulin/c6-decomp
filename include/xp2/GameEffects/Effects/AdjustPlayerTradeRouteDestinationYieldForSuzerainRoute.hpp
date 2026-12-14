#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2350f70
    static const char * GetTypeName();
    // XP2 declaration 0x2350f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432490
    virtual ~AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute();
    // XP2 declaration 0x249f0b0
    AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
