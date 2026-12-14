#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatAttackerIsEmergencyMemberWithScore : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23f2330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438d20
    virtual ~CombatAttackerIsEmergencyMemberWithScore();
    // XP2 declaration 0x262d4d0
    CombatAttackerIsEmergencyMemberWithScore();
};

} // namespace xp2::GameEffects::Requirements
