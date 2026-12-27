#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class OpponentEraAgeMatches final : public GameEffects::Requirements::ConstRequirement {
    int m_Type;
public:
    // XP2 declaration 0x23b6220
    static const char * GetTypeName();
    // XP2 declaration 0x23b6230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b62b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
