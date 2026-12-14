#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TradeRouteBetweenEmergencyMemberAndTarget : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23c99b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24371f0
    virtual ~TradeRouteBetweenEmergencyMemberAndTarget();
    // XP2 declaration 0x25dca90
    TradeRouteBetweenEmergencyMemberAndTarget();
};

} // namespace xp2::GameEffects::Requirements
