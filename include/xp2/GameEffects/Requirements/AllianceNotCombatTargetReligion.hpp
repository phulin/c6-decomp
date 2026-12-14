#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class AllianceNotCombatTargetReligion : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437030
    virtual ~AllianceNotCombatTargetReligion();
    // XP2 declaration 0x25b0d90
    AllianceNotCombatTargetReligion();
};

} // namespace xp2::GameEffects::Requirements
