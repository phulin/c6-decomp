#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement_ValidTerrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f40
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
