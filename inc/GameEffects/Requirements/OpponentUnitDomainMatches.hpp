#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class OpponentUnitDomainMatches final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237b9b0
    static const char * GetTypeName();
    // XP2 declaration 0x237b9c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237b9d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
