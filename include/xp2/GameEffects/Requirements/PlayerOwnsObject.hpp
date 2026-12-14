#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerOwnsObject : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23886c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435340
    virtual ~PlayerOwnsObject();
    // XP2 declaration 0x25357a0
    PlayerOwnsObject();
};

} // namespace xp2::GameEffects::Requirements
