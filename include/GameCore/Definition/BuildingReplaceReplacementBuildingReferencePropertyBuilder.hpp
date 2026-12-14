#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingReplaceReplacementBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingReplaceReplacementBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * replacementBuildingReference);
};

} // namespace GameCore::Definition
