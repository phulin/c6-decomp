#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23484b0
    static const char * GetTypeName();
    // XP2 declaration 0x23484c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431580
    virtual ~AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic();
    // XP2 declaration 0x247afd0
    AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
