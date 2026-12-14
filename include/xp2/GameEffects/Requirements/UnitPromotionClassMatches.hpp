#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitPromotionClassMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23984e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24356f0
    virtual ~UnitPromotionClassMatches();
    // XP2 declaration 0x255eeb0
    UnitPromotionClassMatches();
};

} // namespace xp2::GameEffects::Requirements
