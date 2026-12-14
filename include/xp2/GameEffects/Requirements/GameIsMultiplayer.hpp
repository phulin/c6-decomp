#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameIsMultiplayer : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237a320
    static const char * GetTypeName();
    // XP2 declaration 0x237a330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237a340
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x237a350
    virtual ~GameIsMultiplayer();
private:
    // XP2 declaration 0x237a370
    virtual GameEffects::RequirementState Test();
public:
    // XP2 declaration 0x250f5f0
    GameIsMultiplayer();
};

} // namespace xp2::GameEffects::Requirements
