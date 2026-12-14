#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteYieldPerImprovementInTargetCity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2351660
    static const char * GetTypeName();
    // XP2 declaration 0x2351670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432530
    virtual ~AdjustPlayerTradeRouteYieldPerImprovementInTargetCity();
    // XP2 declaration 0x24a0c60
    AdjustPlayerTradeRouteYieldPerImprovementInTargetCity();
private:
    int m_Amount;  // 0x8
    bool b_AffectsOrigin;  // 0xc
    bool b_AffectsDestination;  // 0xd
    GameCore::YieldTypes m_YieldType;  // 0x10
    GameCore::ImprovementTypes m_ImprovementType;  // 0x14
};

} // namespace xp2::GameEffects::Effects
