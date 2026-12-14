#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitDeathKilledBySpecificUnitType : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23962c0
    static const char * GetTypeName();
    // XP2 declaration 0x23962d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23962e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x24355d0
    virtual ~UnitDeathKilledBySpecificUnitType();
    // XP2 declaration 0x2556480
    UnitDeathKilledBySpecificUnitType();
};

} // namespace xp2::GameEffects::Requirements
