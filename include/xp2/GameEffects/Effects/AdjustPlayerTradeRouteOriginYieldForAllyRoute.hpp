#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteOriginYieldForAllyRoute : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23510f0
    static const char * GetTypeName();
    // XP2 declaration 0x2351100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24324b0
    virtual ~AdjustPlayerTradeRouteOriginYieldForAllyRoute();
    // XP2 declaration 0x249f650
    AdjustPlayerTradeRouteOriginYieldForAllyRoute();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
