#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class PlayerLeaderTagMatches : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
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

} // namespace GameEffects::Requirements
