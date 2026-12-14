#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingConditionBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingConditionBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BuildingCondition * buildingCondition, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
