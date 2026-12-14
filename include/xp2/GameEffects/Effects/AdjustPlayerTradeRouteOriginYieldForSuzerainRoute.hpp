#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteOriginYieldForSuzerainRoute : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2351270
    static const char * GetTypeName();
    // XP2 declaration 0x2351280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24324d0
    virtual ~AdjustPlayerTradeRouteOriginYieldForSuzerainRoute();
    // XP2 declaration 0x249fbf0
    AdjustPlayerTradeRouteOriginYieldForSuzerainRoute();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
