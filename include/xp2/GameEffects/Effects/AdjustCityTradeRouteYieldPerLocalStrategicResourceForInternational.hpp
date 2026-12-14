#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2348c30
    static const char * GetTypeName();
    // XP2 declaration 0x2348c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431620
    virtual ~AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational();
    // XP2 declaration 0x247cb60
    AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
