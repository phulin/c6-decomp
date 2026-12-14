#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteYieldPerPostInOwnCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2351c20
    static const char * GetTypeName();
    // XP2 declaration 0x2351c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432590
    virtual ~AdjustPlayerTradeRouteYieldPerPostInOwnCity();
    // XP2 declaration 0x24a1cc0
    AdjustPlayerTradeRouteYieldPerPostInOwnCity();
private:
    int m_Amount;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
