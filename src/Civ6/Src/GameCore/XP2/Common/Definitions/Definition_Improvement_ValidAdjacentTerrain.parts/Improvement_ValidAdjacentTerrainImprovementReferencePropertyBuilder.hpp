#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_ValidAdjacentTerrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298cc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298cf0
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
