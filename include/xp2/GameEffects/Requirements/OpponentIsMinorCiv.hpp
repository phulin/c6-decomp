#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentIsMinorCiv : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b6bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437110
    virtual ~OpponentIsMinorCiv();
    // XP2 declaration 0x25b76e0
    OpponentIsMinorCiv();
};

} // namespace xp2::GameEffects::Requirements
