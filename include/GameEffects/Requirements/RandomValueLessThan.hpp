#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class RandomValueLessThan : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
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

} // namespace GameEffects::Requirements
