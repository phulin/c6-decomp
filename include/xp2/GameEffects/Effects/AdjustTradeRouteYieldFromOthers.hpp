#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteYieldFromOthers : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2354f60
    static const char * GetTypeName();
    // XP2 declaration 0x2354f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432b30
    virtual ~AdjustTradeRouteYieldFromOthers();
    // XP2 declaration 0x24af610
    AdjustTradeRouteYieldFromOthers();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
