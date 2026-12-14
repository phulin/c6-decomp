#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentUnitDomainMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237b9c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24351a0
    virtual ~OpponentUnitDomainMatches();
    // XP2 declaration 0x2515580
    OpponentUnitDomainMatches();
};

} // namespace xp2::GameEffects::Requirements
