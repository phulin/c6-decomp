#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentIsDistrict : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237b380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435100
    virtual ~OpponentIsDistrict();
    // XP2 declaration 0x2512e20
    OpponentIsDistrict();
};

} // namespace xp2::GameEffects::Requirements
