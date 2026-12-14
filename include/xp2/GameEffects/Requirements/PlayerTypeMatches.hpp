#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2389470
    static const char * GetTypeName();
    // XP2 declaration 0x2389480
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435360
    virtual ~PlayerTypeMatches();
    // XP2 declaration 0x2538220
    PlayerTypeMatches();
};

} // namespace xp2::GameEffects::Requirements
