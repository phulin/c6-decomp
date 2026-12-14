#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteYieldToOthers : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a8d40
    static const char * GetTypeName();
    // XP2 declaration 0x23a8d50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436470
    virtual ~AdjustTradeRouteYieldToOthers();
    // XP2 declaration 0x25932d0
    AdjustTradeRouteYieldToOthers();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
    bool m_bDomestic;  // 0x10
};

} // namespace xp2::GameEffects::Effects
