#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TradeRouteBetweenEmergencyMembers : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23c9ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437210
    virtual ~TradeRouteBetweenEmergencyMembers();
    // XP2 declaration 0x25dd270
    TradeRouteBetweenEmergencyMembers();
};

} // namespace xp2::GameEffects::Requirements
