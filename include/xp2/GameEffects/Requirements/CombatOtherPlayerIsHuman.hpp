#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatOtherPlayerIsHuman : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2377d10
    static const char * GetTypeName();
    // XP2 declaration 0x2377d20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377d30
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2377d40
    virtual ~CombatOtherPlayerIsHuman();
private:
    // XP2 declaration 0x2377d60
    virtual GameEffects::RequirementState Test();
public:
    // XP2 declaration 0x2506920
    CombatOtherPlayerIsHuman();
};

} // namespace xp2::GameEffects::Requirements
