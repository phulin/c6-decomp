#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerTradeRouteCompleted : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a7380
    static const char * GetTypeName();
    // XP2 declaration 0x23a7390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436230
    virtual ~AdjustPlayerEraScorePerTradeRouteCompleted();
    // XP2 declaration 0x258d0f0
    AdjustPlayerEraScorePerTradeRouteCompleted();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
