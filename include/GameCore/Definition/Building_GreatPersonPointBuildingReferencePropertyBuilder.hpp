#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_GreatPersonPointBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<Building_GreatPersonPointBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
