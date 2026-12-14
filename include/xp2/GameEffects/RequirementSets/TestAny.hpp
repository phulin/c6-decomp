#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/RequirementSets/SimpleRequirementSet.hpp"

namespace xp2::GameEffects::RequirementSets {

class TestAny : public GameEffects::RequirementSets::SimpleRequirementSet {
public:
    // XP2 declaration 0x23379f0
    static const char * GetTypeName();
    // XP2 declaration 0x2337a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430ac0
    virtual ~TestAny();
    // XP2 declaration 0x244dab0
    TestAny();
};

} // namespace xp2::GameEffects::RequirementSets
