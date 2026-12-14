#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentUnitTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237bef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435200
    virtual ~OpponentUnitTypeMatches();
    // XP2 declaration 0x2516d20
    OpponentUnitTypeMatches();
};

} // namespace xp2::GameEffects::Requirements
