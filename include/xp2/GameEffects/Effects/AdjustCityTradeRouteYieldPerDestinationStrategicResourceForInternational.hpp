#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2348630
    static const char * GetTypeName();
    // XP2 declaration 0x2348640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24315a0
    virtual ~AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational();
    // XP2 declaration 0x247b530
    AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
