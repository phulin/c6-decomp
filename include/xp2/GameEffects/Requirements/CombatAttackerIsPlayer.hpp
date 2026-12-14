#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatAttackerIsPlayer : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436fd0
    virtual ~CombatAttackerIsPlayer();
    // XP2 declaration 0x25af5f0
    CombatAttackerIsPlayer();
};

} // namespace xp2::GameEffects::Requirements
