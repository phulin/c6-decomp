#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GoldenAgeTradeRouteCapacity : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23dc930
    static const char * GetTypeName();
    // XP2 declaration 0x23dc940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438b20
    virtual ~GoldenAgeTradeRouteCapacity();
    // XP2 declaration 0x261dfc0
    GoldenAgeTradeRouteCapacity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
