#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTradeRouteYieldForInternational : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23481b0
    static const char * GetTypeName();
    // XP2 declaration 0x23481c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431540
    virtual ~AdjustCityTradeRouteYieldForInternational();
    // XP2 declaration 0x247a4d0
    AdjustCityTradeRouteYieldForInternational();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
