#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatResultsUnitDied : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437050
    virtual ~CombatResultsUnitDied();
    // XP2 declaration 0x25b1570
    CombatResultsUnitDied();
};

} // namespace xp2::GameEffects::Requirements
