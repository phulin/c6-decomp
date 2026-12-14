#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2378080
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435080
    virtual ~CombatTypeMatches();
    // XP2 declaration 0x25080c0
    CombatTypeMatches();
};

} // namespace xp2::GameEffects::Requirements
