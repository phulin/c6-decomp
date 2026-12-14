#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatDefenderIsEmergencyMemberWithScore : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23f2430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438d40
    virtual ~CombatDefenderIsEmergencyMemberWithScore();
    // XP2 declaration 0x262dcb0
    CombatDefenderIsEmergencyMemberWithScore();
};

} // namespace xp2::GameEffects::Requirements
