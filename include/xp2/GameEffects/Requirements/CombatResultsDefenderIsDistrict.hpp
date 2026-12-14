#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CombatResultsDefenderIsDistrict : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2377fd0
    static const char * GetTypeName();
    // XP2 declaration 0x2377fe0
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

} // namespace xp2::GameEffects::Requirements
