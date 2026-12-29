#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ImprovementPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297710
    static const char * GetPropertySql();
    // XP2 declaration 0x2297720
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
