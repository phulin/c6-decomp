#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CivilizationLevel final : public GameEffects::Requirements::SimpleRequirement {
    int m_OwnerCivLevelHash;
    int m_OpponentCivLevelHash;
public:
    // XP2 declaration 0x2377b40
    static const char * GetTypeName();
    // XP2 declaration 0x2377b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377b60
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2377c60
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
