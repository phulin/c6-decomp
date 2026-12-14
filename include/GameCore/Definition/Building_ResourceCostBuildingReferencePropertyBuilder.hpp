#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_ResourceCostBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2287a90
    static void AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
