#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a77a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a77b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24362b0
    virtual ~AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin();
    // XP2 declaration 0x258e6a0
    AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin();
private:
    GameCore::FixedPoint m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
