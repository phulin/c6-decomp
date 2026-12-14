#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Project_BuildingCostConsumedBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229b850
    static const char * GetPropertySql();
    // XP2 declaration 0x229b890
    static void AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Building * consumedBuildingReference);
};

} // namespace xp2::GameCore::Definition
