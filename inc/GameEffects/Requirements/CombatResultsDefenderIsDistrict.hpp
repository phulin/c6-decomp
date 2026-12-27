#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class CombatResultsDefenderIsDistrict final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2377fd0
    static const char * GetTypeName();
    // XP2 declaration 0x2377fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377ff0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
