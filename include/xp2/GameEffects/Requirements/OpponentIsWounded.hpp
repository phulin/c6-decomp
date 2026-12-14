#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentIsWounded : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237b8c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435180
    virtual ~OpponentIsWounded();
    // XP2 declaration 0x2514da0
    OpponentIsWounded();
};

} // namespace xp2::GameEffects::Requirements
