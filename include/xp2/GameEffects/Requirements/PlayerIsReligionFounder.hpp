#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsReligionFounder : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2386be0
    static const char * GetTypeName();
    // XP2 declaration 0x2386bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24352c0
    virtual ~PlayerIsReligionFounder();
    // XP2 declaration 0x2530550
    PlayerIsReligionFounder();
};

} // namespace xp2::GameEffects::Requirements
