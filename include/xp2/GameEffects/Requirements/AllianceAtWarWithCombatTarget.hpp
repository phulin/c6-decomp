#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class AllianceAtWarWithCombatTarget : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23af840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436f90
    virtual ~AllianceAtWarWithCombatTarget();
    // XP2 declaration 0x25a47f0
    AllianceAtWarWithCombatTarget();
};

} // namespace xp2::GameEffects::Requirements
