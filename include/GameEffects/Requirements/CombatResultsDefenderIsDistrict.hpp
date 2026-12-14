#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class CombatResultsDefenderIsDistrict : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377ff0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435060
    virtual ~CombatResultsDefenderIsDistrict();
    // XP2 declaration 0x25078e0
    CombatResultsDefenderIsDistrict();
};

} // namespace GameEffects::Requirements
