#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitHasPromotion : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2396fb0
    static const char * GetTypeName();
    // XP2 declaration 0x2396fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396fd0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435690
    virtual ~UnitHasPromotion();
    // XP2 declaration 0x255a630
    UnitHasPromotion();
};

} // namespace xp2::GameEffects::Requirements
