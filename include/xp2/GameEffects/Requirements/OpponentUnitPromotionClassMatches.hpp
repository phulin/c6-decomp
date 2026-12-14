#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentUnitPromotionClassMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237bb90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24351c0
    virtual ~OpponentUnitPromotionClassMatches();
    // XP2 declaration 0x2515d60
    OpponentUnitPromotionClassMatches();
};

} // namespace xp2::GameEffects::Requirements
