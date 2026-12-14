#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class UnitFormationClassMatches : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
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
