#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class CombatVersusTypeMatches final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4c70
    static const char * GetTypeName();
    // XP2 declaration 0x23b4c80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b4c90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
