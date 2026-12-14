#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class PlayerIsBarbarian : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2385e90
    static const char * GetTypeName();
    // XP2 declaration 0x2385ea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2385eb0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435260
    virtual ~PlayerIsBarbarian();
    // XP2 declaration 0x252cd20
    PlayerIsBarbarian();
};

} // namespace GameEffects::Requirements
