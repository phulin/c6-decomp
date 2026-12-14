#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class CombatResultsAttackingUnitHasTag : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2377eb0
    static const char * GetTypeName();
    // XP2 declaration 0x2377ec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377ed0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435040
    virtual ~CombatResultsAttackingUnitHasTag();
    // XP2 declaration 0x2507100
    CombatResultsAttackingUnitHasTag();
};

} // namespace GameEffects::Requirements
