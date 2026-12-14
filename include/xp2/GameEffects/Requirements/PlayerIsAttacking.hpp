#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsAttacking : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2385e00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435240
    virtual ~PlayerIsAttacking();
    // XP2 declaration 0x252c540
    PlayerIsAttacking();
};

} // namespace xp2::GameEffects::Requirements
