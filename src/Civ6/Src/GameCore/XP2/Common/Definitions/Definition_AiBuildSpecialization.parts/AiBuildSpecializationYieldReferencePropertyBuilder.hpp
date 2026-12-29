#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class AiBuildSpecialization; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class AiBuildSpecializationYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282e80
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e90
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
