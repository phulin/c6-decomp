#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class UnitDeathSpecificUnitType : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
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

} // namespace GameEffects::Requirements
