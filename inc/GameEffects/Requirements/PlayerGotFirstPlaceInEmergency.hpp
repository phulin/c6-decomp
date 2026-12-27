#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerGotFirstPlaceInEmergency final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23f2e50
    static const char * GetTypeName();
    // XP2 declaration 0x23f2e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f2e70
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
