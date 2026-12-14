#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitDeathKilledByUnit : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23963a0
    static const char * GetTypeName();
    // XP2 declaration 0x23963b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23963c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x24355f0
    virtual ~UnitDeathKilledByUnit();
    // XP2 declaration 0x2556c80
    UnitDeathKilledByUnit();
};

} // namespace xp2::GameEffects::Requirements
