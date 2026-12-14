#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class FoundForeignContinentCityTradeRouteCapacity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23dc820
    static const char * GetTypeName();
    // XP2 declaration 0x23dc830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438b00
    virtual ~FoundForeignContinentCityTradeRouteCapacity();
    // XP2 declaration 0x261da60
    FoundForeignContinentCityTradeRouteCapacity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
