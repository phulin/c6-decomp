#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameVictoryEnabled : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237a9f0
    static const char * GetTypeName();
    // XP2 declaration 0x237aa00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24350c0
    virtual ~GameVictoryEnabled();
    // XP2 declaration 0x2510df0
    GameVictoryEnabled();
};

} // namespace xp2::GameEffects::Requirements
