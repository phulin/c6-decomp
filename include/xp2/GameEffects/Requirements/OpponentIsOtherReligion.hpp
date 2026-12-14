#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentIsOtherReligion : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237b530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435140
    virtual ~OpponentIsOtherReligion();
    // XP2 declaration 0x2513de0
    OpponentIsOtherReligion();
};

} // namespace xp2::GameEffects::Requirements
