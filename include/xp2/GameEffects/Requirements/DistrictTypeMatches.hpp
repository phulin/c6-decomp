#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class DistrictTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2379600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24350a0
    virtual ~DistrictTypeMatches();
    // XP2 declaration 0x250c3a0
    DistrictTypeMatches();
};

} // namespace xp2::GameEffects::Requirements
