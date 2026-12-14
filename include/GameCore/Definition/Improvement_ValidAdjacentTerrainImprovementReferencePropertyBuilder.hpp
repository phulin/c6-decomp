#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
