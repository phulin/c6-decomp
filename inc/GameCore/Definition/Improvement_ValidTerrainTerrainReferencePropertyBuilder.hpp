#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidTerrain; }
namespace GameCore::Definition { class Terrain; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298fa0
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Terrain * terrainReference);
};

} // namespace GameCore::Definition
