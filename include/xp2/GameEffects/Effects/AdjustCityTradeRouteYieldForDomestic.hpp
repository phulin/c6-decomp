#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTradeRouteYieldForDomestic : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2348030
    static const char * GetTypeName();
    // XP2 declaration 0x2348040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431520
    virtual ~AdjustCityTradeRouteYieldForDomestic();
    // XP2 declaration 0x2479f70
    AdjustCityTradeRouteYieldForDomestic();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
