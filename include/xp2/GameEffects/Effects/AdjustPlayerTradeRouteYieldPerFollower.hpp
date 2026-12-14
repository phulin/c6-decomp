#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteYieldPerFollower : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23514d0
    static const char * GetTypeName();
    // XP2 declaration 0x23514e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432510
    virtual ~AdjustPlayerTradeRouteYieldPerFollower();
    // XP2 declaration 0x24a06f0
    AdjustPlayerTradeRouteYieldPerFollower();
private:
    GameCore::FixedPoint m_Amount;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
