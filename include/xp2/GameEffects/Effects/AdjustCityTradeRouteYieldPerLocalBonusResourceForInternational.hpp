#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2348930
    static const char * GetTypeName();
    // XP2 declaration 0x2348940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24315e0
    virtual ~AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational();
    // XP2 declaration 0x247c020
    AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
