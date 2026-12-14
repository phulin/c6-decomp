#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234efd0
    static const char * GetTypeName();
    // XP2 declaration 0x234efe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432170
    virtual ~AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity();
    // XP2 declaration 0x24972c0
    AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity();
private:
    int m_Amount;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
    GameCore::ImprovementTypes m_ImprovementType;  // 0x10
};

} // namespace xp2::GameEffects::Effects
