#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingAdjacentImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingAdjacentImprovementReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Improvement * adjacentImprovementReference);
};

} // namespace GameCore::Definition
