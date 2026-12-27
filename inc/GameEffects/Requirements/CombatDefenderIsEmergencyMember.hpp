#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class CombatDefenderIsEmergencyMember final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4730
    static const char * GetTypeName();
    // XP2 declaration 0x23b4740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b4750
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
