#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitEraTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2396a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435650
    virtual ~UnitEraTypeMatches();
    // XP2 declaration 0x2558c40
    UnitEraTypeMatches();
};

} // namespace xp2::GameEffects::Requirements
