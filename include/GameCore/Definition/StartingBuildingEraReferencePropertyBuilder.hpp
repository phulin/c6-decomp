#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBuildingEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingBuildingEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321240
    static const char * GetPropertySql();
    // XP2 declaration 0x2321250
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
