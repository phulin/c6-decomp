#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsSameSex : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bfd10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437170
    virtual ~PlayerIsSameSex();
    // XP2 declaration 0x25cb650
    PlayerIsSameSex();
};

} // namespace xp2::GameEffects::Requirements
