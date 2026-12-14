#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteWaterRange : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23549a0
    static const char * GetTypeName();
    // XP2 declaration 0x23549b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ab0
    virtual ~AdjustTradeRouteWaterRange();
    // XP2 declaration 0x24adf80
    AdjustTradeRouteWaterRange();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
