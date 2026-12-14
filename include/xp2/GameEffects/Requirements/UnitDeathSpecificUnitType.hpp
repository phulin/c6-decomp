#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitDeathSpecificUnitType : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2396440
    static const char * GetTypeName();
    // XP2 declaration 0x2396450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396460
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435610
    virtual ~UnitDeathSpecificUnitType();
    // XP2 declaration 0x2557460
    UnitDeathSpecificUnitType();
};

} // namespace xp2::GameEffects::Requirements
