#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingPrereqPrereqBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingPrereqPrereqBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * prereqBuildingReference);
};

} // namespace GameCore::Definition
