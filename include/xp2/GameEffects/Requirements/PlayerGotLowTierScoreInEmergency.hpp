#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerGotLowTierScoreInEmergency : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23f2fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23f2fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438da0
    virtual ~PlayerGotLowTierScoreInEmergency();
    // XP2 declaration 0x2630c80
    PlayerGotLowTierScoreInEmergency();
};

} // namespace xp2::GameEffects::Requirements
