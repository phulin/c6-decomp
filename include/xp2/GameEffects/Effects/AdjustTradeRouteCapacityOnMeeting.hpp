#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteCapacityOnMeeting : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23548b0
    static const char * GetTypeName();
    // XP2 declaration 0x23548c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432a90
    virtual ~AdjustTradeRouteCapacityOnMeeting();
    // XP2 declaration 0x24ada20
    AdjustTradeRouteCapacityOnMeeting();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
