#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentIsBarbarian : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b67a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24370d0
    virtual ~OpponentIsBarbarian();
    // XP2 declaration 0x25b6720
    OpponentIsBarbarian();
};

} // namespace xp2::GameEffects::Requirements
