#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatVersusTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4c80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437070
    virtual ~CombatVersusTypeMatches();
    // XP2 declaration 0x25b1d50
    CombatVersusTypeMatches();
};

} // namespace xp2::GameEffects::Requirements
