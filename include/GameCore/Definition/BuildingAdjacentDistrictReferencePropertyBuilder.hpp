#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingAdjacentDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingAdjacentDistrictReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * adjacentDistrictReference);
};

} // namespace GameCore::Definition
