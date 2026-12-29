#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerIsReligionFounder final : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2386be0
    static const char * GetTypeName();
    // XP2 declaration 0x2386bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2386c00
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
