#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23988b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435730
    virtual ~UnitTypeMatches();
    // XP2 declaration 0x255fe70
    UnitTypeMatches();
};

} // namespace xp2::GameEffects::Requirements
