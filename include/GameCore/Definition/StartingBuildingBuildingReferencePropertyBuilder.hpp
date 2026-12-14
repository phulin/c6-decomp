#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBuildingBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<StartingBuildingBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23211b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23211c0
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
