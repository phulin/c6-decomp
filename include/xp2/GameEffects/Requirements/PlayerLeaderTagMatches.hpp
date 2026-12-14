#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerLeaderTagMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23870d0
    static const char * GetTypeName();
    // XP2 declaration 0x23870e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2387110
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435300
    virtual ~PlayerLeaderTagMatches();
    // XP2 declaration 0x2531f40
    PlayerLeaderTagMatches();
};

} // namespace xp2::GameEffects::Requirements
