#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatDefenderIsPlayer : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437010
    virtual ~CombatDefenderIsPlayer();
    // XP2 declaration 0x25b05b0
    CombatDefenderIsPlayer();
};

} // namespace xp2::GameEffects::Requirements
