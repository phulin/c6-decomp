#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitIsBarbarian : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2397910
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24356b0
    virtual ~UnitIsBarbarian();
    // XP2 declaration 0x255c670
    UnitIsBarbarian();
};

} // namespace xp2::GameEffects::Requirements
