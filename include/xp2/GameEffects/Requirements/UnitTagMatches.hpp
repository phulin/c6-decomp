#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitTagMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23986e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435710
    virtual ~UnitTagMatches();
    // XP2 declaration 0x255f690
    UnitTagMatches();
};

} // namespace xp2::GameEffects::Requirements
