#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class NeverMet : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x233aa70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430be0
    virtual ~NeverMet();
    // XP2 declaration 0x2454cb0
    NeverMet();
};

} // namespace xp2::GameEffects::Requirements
