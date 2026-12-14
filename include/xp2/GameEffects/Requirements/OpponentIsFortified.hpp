#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentIsFortified : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237b430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435120
    virtual ~OpponentIsFortified();
    // XP2 declaration 0x2513600
    OpponentIsFortified();
};

} // namespace xp2::GameEffects::Requirements
