#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_ConstRequirement.h"

namespace GameEffects::Requirements {

class CombatAttackerIsPlayer final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b4660
    static const char * GetTypeName();
    // XP2 declaration 0x23b4670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b4680
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
