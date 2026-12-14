#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingPrereqBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287470
    static const char * GetPropertySql();
    // XP2 declaration 0x22874b0
    static void AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * buildingReference);
};

} // namespace xp2::GameCore::Definition
