#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitDomainMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23968d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435630
    virtual ~UnitDomainMatches();
    // XP2 declaration 0x2558460
    UnitDomainMatches();
};

} // namespace xp2::GameEffects::Requirements
