#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23487b0
    static const char * GetTypeName();
    // XP2 declaration 0x23487c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24315c0
    virtual ~AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic();
    // XP2 declaration 0x247ba90
    AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
