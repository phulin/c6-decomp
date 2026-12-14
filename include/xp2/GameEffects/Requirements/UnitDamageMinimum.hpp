#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitDamageMinimum : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23961c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24355b0
    virtual ~UnitDamageMinimum();
    // XP2 declaration 0x2555ca0
    UnitDamageMinimum();
};

} // namespace xp2::GameEffects::Requirements
