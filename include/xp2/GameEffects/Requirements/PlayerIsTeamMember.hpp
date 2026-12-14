#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsTeamMember : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2386fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24352e0
    virtual ~PlayerIsTeamMember();
    // XP2 declaration 0x2531750
    PlayerIsTeamMember();
};

} // namespace xp2::GameEffects::Requirements
