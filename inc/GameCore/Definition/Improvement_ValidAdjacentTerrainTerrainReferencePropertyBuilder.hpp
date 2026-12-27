#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidAdjacentTerrain; }
namespace GameCore::Definition { class Terrain; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298d10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298d20
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Terrain * terrainReference);
};

} // namespace GameCore::Definition
