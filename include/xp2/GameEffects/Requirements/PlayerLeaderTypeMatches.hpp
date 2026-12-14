#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerLeaderTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2387250
    static const char * GetTypeName();
    // XP2 declaration 0x2387260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2387290
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435320
    virtual ~PlayerLeaderTypeMatches();
    // XP2 declaration 0x2532730
    PlayerLeaderTypeMatches();
};

} // namespace xp2::GameEffects::Requirements
