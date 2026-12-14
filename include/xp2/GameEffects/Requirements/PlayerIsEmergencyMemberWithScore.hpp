#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsEmergencyMemberWithScore : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23f3b40
    static const char * GetTypeName();
    // XP2 declaration 0x23f3b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438dc0
    virtual ~PlayerIsEmergencyMemberWithScore();
    // XP2 declaration 0x2632cc0
    PlayerIsEmergencyMemberWithScore();
};

} // namespace xp2::GameEffects::Requirements
