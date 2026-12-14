#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsMinor : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2386490
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24352a0
    virtual ~PlayerIsMinor();
    // XP2 declaration 0x252ed20
    PlayerIsMinor();
};

} // namespace xp2::GameEffects::Requirements
