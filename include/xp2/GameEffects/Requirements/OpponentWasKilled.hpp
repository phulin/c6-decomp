#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentWasKilled : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b6cf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437130
    virtual ~OpponentWasKilled();
    // XP2 declaration 0x25b7ed0
    OpponentWasKilled();
};

} // namespace xp2::GameEffects::Requirements
