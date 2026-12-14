#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsEmergencyTarget : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23bf640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437150
    virtual ~PlayerIsEmergencyTarget();
    // XP2 declaration 0x25c9e30
    PlayerIsEmergencyTarget();
};

} // namespace xp2::GameEffects::Requirements
