#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit_BuildingPrereq * unit_BuildingPrereq, const GameCore::Definition::Building * prereqBuildingReference);
};

} // namespace GameCore::Definition
