#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasCivilizationOrLeaderTrait final : public GameEffects::Requirements::SimpleRequirement {
    const char * m_szTrait;
public:
    // XP2 declaration 0x2380320
    virtual ~PlayerHasCivilizationOrLeaderTrait() = default;
    // XP2 declaration 0x2380270
    static const char * GetTypeName();
    // XP2 declaration 0x2380280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2380290
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2380340
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
