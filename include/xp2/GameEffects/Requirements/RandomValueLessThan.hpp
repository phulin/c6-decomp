#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class RandomValueLessThan : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2390e80
    static const char * GetTypeName();
    // XP2 declaration 0x2390e90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2390ea0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435590
    virtual ~RandomValueLessThan();
    // XP2 declaration 0x254e690
    RandomValueLessThan();
};

} // namespace xp2::GameEffects::Requirements
