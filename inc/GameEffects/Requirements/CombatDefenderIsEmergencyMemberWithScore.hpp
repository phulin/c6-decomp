#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class CombatDefenderIsEmergencyMemberWithScore final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23f2420
    static const char * GetTypeName();
    // XP2 declaration 0x23f2430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f2440
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
