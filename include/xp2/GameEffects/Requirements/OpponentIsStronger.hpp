#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentIsStronger : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237b740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435160
    virtual ~OpponentIsStronger();
    // XP2 declaration 0x25145c0
    OpponentIsStronger();
};

} // namespace xp2::GameEffects::Requirements
