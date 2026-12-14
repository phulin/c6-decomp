#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingCityAdjacentTerrainReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingCityAdjacentTerrainReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Terrain * cityAdjacentTerrainReference);
};

} // namespace GameCore::Definition
