#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentUnitTagMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237bd60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24351e0
    virtual ~OpponentUnitTagMatches();
    // XP2 declaration 0x2516540
    OpponentUnitTagMatches();
};

} // namespace xp2::GameEffects::Requirements
