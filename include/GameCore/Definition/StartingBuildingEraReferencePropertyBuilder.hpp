#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBuildingEraReferencePropertyBuilder : public ScalerPropertyBuilder<StartingBuildingEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
