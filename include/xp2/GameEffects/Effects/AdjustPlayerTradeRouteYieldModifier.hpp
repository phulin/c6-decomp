#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteYieldModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a8000
    static const char * GetTypeName();
    // XP2 declaration 0x23a8010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436370
    virtual ~AdjustPlayerTradeRouteYieldModifier();
    // XP2 declaration 0x25906f0
    AdjustPlayerTradeRouteYieldModifier();
private:
    int m_Amount;  // 0x8
    bool b_AffectsOrigin;  // 0xc
    bool b_AffectsDestination;  // 0xd
    GameCore::YieldTypes m_YieldType;  // 0x10
};

} // namespace xp2::GameEffects::Effects
