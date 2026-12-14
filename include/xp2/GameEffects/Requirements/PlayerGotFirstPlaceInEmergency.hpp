#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerGotFirstPlaceInEmergency : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23f2e50
    static const char * GetTypeName();
    // XP2 declaration 0x23f2e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438d60
    virtual ~PlayerGotFirstPlaceInEmergency();
    // XP2 declaration 0x262fcc0
    PlayerGotFirstPlaceInEmergency();
};

} // namespace xp2::GameEffects::Requirements
