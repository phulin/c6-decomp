#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingPrereqPrereqBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingPrereqPrereqBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22874d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22874e0
    static void AssignProperty(GameCore::Definition::BuildingPrereq * buildingPrereq, const GameCore::Definition::Building * prereqBuildingReference);
};

} // namespace xp2::GameCore::Definition
