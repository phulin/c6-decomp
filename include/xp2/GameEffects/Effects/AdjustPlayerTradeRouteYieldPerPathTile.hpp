#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteYieldPerPathTile : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2351910
    static const char * GetTypeName();
    // XP2 declaration 0x2351920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432550
    virtual ~AdjustPlayerTradeRouteYieldPerPathTile();
    // XP2 declaration 0x24a11f0
    AdjustPlayerTradeRouteYieldPerPathTile();
private:
    GameCore::FixedPoint m_Amount;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
