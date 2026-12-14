#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class AlwaysMet : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2338ca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430ae0
    virtual ~AlwaysMet();
    // XP2 declaration 0x2450830
    AlwaysMet();
};

} // namespace xp2::GameEffects::Requirements
