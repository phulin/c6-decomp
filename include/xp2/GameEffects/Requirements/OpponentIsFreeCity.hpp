#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentIsFreeCity : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b6a20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24370f0
    virtual ~OpponentIsFreeCity();
    // XP2 declaration 0x25b6f00
    OpponentIsFreeCity();
};

} // namespace xp2::GameEffects::Requirements
