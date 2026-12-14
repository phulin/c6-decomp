#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298fa0
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Terrain * terrainReference);
};

} // namespace xp2::GameCore::Definition
