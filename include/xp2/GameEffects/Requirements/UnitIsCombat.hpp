#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitIsCombat : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23979c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24356d0
    virtual ~UnitIsCombat();
    // XP2 declaration 0x255ce50
    UnitIsCombat();
};

} // namespace xp2::GameEffects::Requirements
