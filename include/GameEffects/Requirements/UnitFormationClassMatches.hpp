#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class UnitFormationClassMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2396b20
    static const char * GetTypeName();
    // XP2 declaration 0x2396b30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396b40
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435670
    virtual ~UnitFormationClassMatches();
    // XP2 declaration 0x2559420
    UnitFormationClassMatches();
};

} // namespace GameEffects::Requirements
