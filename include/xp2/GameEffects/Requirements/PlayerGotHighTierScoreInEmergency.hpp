#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerGotHighTierScoreInEmergency : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23f2f10
    static const char * GetTypeName();
    // XP2 declaration 0x23f2f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438d80
    virtual ~PlayerGotHighTierScoreInEmergency();
    // XP2 declaration 0x26304a0
    PlayerGotHighTierScoreInEmergency();
};

} // namespace xp2::GameEffects::Requirements
