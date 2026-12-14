#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteYieldPerPostInForeignCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2351aa0
    static const char * GetTypeName();
    // XP2 declaration 0x2351ab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432570
    virtual ~AdjustPlayerTradeRouteYieldPerPostInForeignCity();
    // XP2 declaration 0x24a1760
    AdjustPlayerTradeRouteYieldPerPostInForeignCity();
private:
    int m_Amount;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
