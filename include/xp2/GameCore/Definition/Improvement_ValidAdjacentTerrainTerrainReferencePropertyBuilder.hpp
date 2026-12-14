#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298d10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298d20
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Terrain * terrainReference);
};

} // namespace xp2::GameCore::Definition
