#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHandicapAtOrAbove final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::HandicapTypes m_handicap;
public:
    // XP2 declaration 0x237f450
    static const char * GetTypeName();
    // XP2 declaration 0x237f460
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237f470
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237f4e0
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
