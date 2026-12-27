#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class AllianceAtWarWithCombatTarget final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23af830
    static const char * GetTypeName();
    // XP2 declaration 0x23af840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23af850
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
