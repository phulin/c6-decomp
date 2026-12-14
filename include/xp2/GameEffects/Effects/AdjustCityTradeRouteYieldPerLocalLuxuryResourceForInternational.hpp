#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2348ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2348ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431600
    virtual ~AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational();
    // XP2 declaration 0x247c5c0
    AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
