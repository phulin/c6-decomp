#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidTerrainPrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_ValidTerrainPrereqTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
