#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/RequirementSets/SimpleRequirementSet.hpp"

namespace xp2::GameEffects::RequirementSets {

class TestAll : public GameEffects::RequirementSets::SimpleRequirementSet {
public:
    // XP2 declaration 0x23376c0
    static const char * GetTypeName();
    // XP2 declaration 0x23376d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430aa0
    virtual ~TestAll();
    // XP2 declaration 0x244d4a0
    TestAll();
};

} // namespace xp2::GameEffects::RequirementSets
