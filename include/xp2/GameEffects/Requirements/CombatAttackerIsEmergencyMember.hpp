#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatAttackerIsEmergencyMember : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4580
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436fb0
    virtual ~CombatAttackerIsEmergencyMember();
    // XP2 declaration 0x25aee10
    CombatAttackerIsEmergencyMember();
};

} // namespace xp2::GameEffects::Requirements
