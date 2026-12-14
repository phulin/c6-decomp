#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TradeRouteDestinationIsCityState : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23c9bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437230
    virtual ~TradeRouteDestinationIsCityState();
    // XP2 declaration 0x25dda50
    TradeRouteDestinationIsCityState();
};

} // namespace xp2::GameEffects::Requirements
