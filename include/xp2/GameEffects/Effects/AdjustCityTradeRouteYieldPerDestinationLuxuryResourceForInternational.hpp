#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2348330
    static const char * GetTypeName();
    // XP2 declaration 0x2348340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431560
    virtual ~AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational();
    // XP2 declaration 0x247aa60
    AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
