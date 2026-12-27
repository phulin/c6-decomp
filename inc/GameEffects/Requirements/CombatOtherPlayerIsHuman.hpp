#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CombatOtherPlayerIsHuman final : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2377d40
    virtual ~CombatOtherPlayerIsHuman() = default;
    // XP2 declaration 0x2377d10
    static const char * GetTypeName();
    // XP2 declaration 0x2377d20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377d30
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2377d60
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
