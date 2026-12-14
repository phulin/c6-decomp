#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingPrereqPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22874d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22874e0
    static void AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * prereqBuildingReference);
};

} // namespace GameCore::Definition
