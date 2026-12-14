#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23550e0
    static const char * GetTypeName();
    // XP2 declaration 0x23550f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432b50
    virtual ~AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic();
    // XP2 declaration 0x24afbb0
    AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
