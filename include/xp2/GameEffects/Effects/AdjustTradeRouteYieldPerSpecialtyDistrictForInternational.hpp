#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteYieldPerSpecialtyDistrictForInternational : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a8bc0
    static const char * GetTypeName();
    // XP2 declaration 0x23a8bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436450
    virtual ~AdjustTradeRouteYieldPerSpecialtyDistrictForInternational();
    // XP2 declaration 0x2592d20
    AdjustTradeRouteYieldPerSpecialtyDistrictForInternational();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
