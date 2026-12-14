#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatDefenderIsEmergencyMember : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436ff0
    virtual ~CombatDefenderIsEmergencyMember();
    // XP2 declaration 0x25afdd0
    CombatDefenderIsEmergencyMember();
};

} // namespace xp2::GameEffects::Requirements
