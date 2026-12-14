#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287470
    static const char * GetPropertySql();
    // XP2 declaration 0x22874b0
    static void AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
