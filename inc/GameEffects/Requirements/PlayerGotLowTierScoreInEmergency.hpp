#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerGotLowTierScoreInEmergency final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23f2fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23f2fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f2ff0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
