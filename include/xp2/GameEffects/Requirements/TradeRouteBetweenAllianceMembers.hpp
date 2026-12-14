#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TradeRouteBetweenAllianceMembers : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23c9880
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24371d0
    virtual ~TradeRouteBetweenAllianceMembers();
    // XP2 declaration 0x25dc2b0
    TradeRouteBetweenAllianceMembers();
};

} // namespace xp2::GameEffects::Requirements
