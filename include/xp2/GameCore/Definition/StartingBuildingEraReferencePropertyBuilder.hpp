#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartingBuildingEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingBuildingEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321240
    static const char * GetPropertySql();
    // XP2 declaration 0x2321250
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Era * eraReference);
};

} // namespace xp2::GameCore::Definition
